/*
 * This file is part of the CMaNGOS Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 */

#include "Common.h"
#include "Server/WorldPacket.h"
#include "Server/WorldSession.h"
#include "Server/Opcodes.h"
#include "Log/Log.h"
#include "Entities/Player.h"
#include "Movement/MoveSpline.h"
#include "Maps/MapManager.h"
#include "Entities/Transports.h"
#include "BattleGround/BattleGround.h"
#include "WaypointMovementGenerator.h"
#include "Maps/MapPersistentStateMgr.h"
#include "Globals/ObjectMgr.h"
#include "World/World.h"
#include "Anticheat/Anticheat.hpp"

void WorldSession::HandleMoveWorldportAckOpcode(WorldPacket& /*recv_data*/)
{
    DEBUG_LOG("WORLD: got MSG_MOVE_WORLDPORT_ACK.");
    HandleMoveWorldportAckOpcode();
}

void WorldSession::HandleMoveWorldportAckOpcode()
{
    if (!GetPlayer())
        return;

    // ignore unexpected far teleports
    if (!GetPlayer()->IsBeingTeleportedFar())
        return;

    // get start teleport coordinates (will used later in fail case)
    WorldLocation old_loc;
    GetPlayer()->GetPosition(old_loc);

    // get the teleport destination
    WorldLocation& loc = GetPlayer()->GetTeleportDest();

    // possible errors in the coordinate validity check (only cheating case possible)
    if (!MapManager::IsValidMapCoord(loc.mapid, loc.coord_x, loc.coord_y, loc.coord_z, loc.orientation))
    {
        sLog.outError("WorldSession::HandleMoveWorldportAckOpcode: %s was teleported far to a not valid location "
                      "(map:%u, x:%f, y:%f, z:%f) We port him to his homebind instead..",
                      GetPlayer()->GetGuidStr().c_str(), loc.mapid, loc.coord_x, loc.coord_y, loc.coord_z);
        // stop teleportation else we would try this again and again in LogoutPlayer...
        GetPlayer()->SetSemaphoreTeleportFar(false);
        // and teleport the player to a valid place
        GetPlayer()->TeleportToHomebind();
        return;
    }

    // get the destination map entry, not the current one, this will fix homebind and reset greeting
    MapEntry const* mEntry = sMapStore.LookupEntry(loc.mapid);
    
    // the player is outside the world: sending it back is a far teleport, which needs no map
    auto returnHomeFunc = [player = GetPlayer(), old_loc]()
    {
        player->SetSemaphoreTeleportFar(false);

        // Teleport to previous place, if cannot be ported back TP to homebind place
        if (!player->TeleportTo(old_loc))
        {
            DETAIL_LOG("WorldSession::HandleMoveWorldportAckOpcode: %s cannot be ported to his previous place, teleporting him to his homebind place...",
                player->GetGuidStr().c_str());
            player->TeleportToHomebind();
        }
    };

    Map* map = nullptr;

    // prevent crash at attempt landing to not existed battleground instance
    if (mEntry->IsBattleGround())
    {
        if (GetPlayer()->GetBattleGroundId())
            map = sMapMgr.FindMap(loc.mapid, GetPlayer()->GetBattleGroundId());

        if (!map)
        {
            DETAIL_LOG("WorldSession::HandleMoveWorldportAckOpcode: %s was teleported far to nonexisten battleground instance "
                       " (map:%u, x:%f, y:%f, z:%f) Trying to port him to his previous place..",
                       GetPlayer()->GetGuidStr().c_str(), loc.mapid, loc.coord_x, loc.coord_y, loc.coord_z);

            // without the id of a battleground that is gone, the player cannot be sent back onto a battleground map; the
            // queue slot of its invitation is freed, as at a leave
            GetPlayer()->RemoveBattleGroundQueueIdForInstance(GetPlayer()->GetBattleGroundId());
            GetPlayer()->SetBattleGroundId(0, BATTLEGROUND_TYPE_NONE);
            GetPlayer()->SetBGTeam(TEAM_NONE);

            returnHomeFunc();
            return;
        }
    }

    uint32 miscRequirement = 0;
    // conditions may change during the transfer: the area trigger given to the teleport is checked again, else the entrance
    // trigger of the map
    AreaTrigger const* at = GetPlayer()->GetTeleportTrigger();
    if (!at)
        at = sObjectMgr.GetMapEntranceTrigger(loc.mapid);
    if (at)
    {
        if (AREA_LOCKSTATUS_OK != GetPlayer()->GetAreaTriggerLockStatus(at, miscRequirement))
        {
            returnHomeFunc();
            return;
        }
    }

    InstanceTemplate const* mInstance = ObjectMgr::GetInstanceTemplate(loc.mapid);

    // reset instance validity, except if going to an instance inside an instance
    if (!GetPlayer()->m_InstanceValid && !mInstance)
        GetPlayer()->m_InstanceValid = true;

    GetPlayer()->SetSemaphoreTeleportFar(false);

    // relocate the player to the teleport destination
    if (!map)
        map = sMapMgr.CreateMap(loc.mapid, GetPlayer());

    // if dead player is entering an instance of same id but corpse is not found, likely means entering different instance id
    if (GetPlayer()->IsDelayedResurrect() && !map->GetCorpse(GetPlayer()->GetObjectGuid()) && at)
    {
        // respawn at entrance
        loc.coord_x = at->target_X;
        loc.coord_y = at->target_Y;
        loc.coord_z = at->target_Z;
    }

    GetPlayer()->SetMap(map);
    bool found = true;
    if (GetPlayer()->m_teleportTransport)
    {
        found = false;
        GetPlayer()->m_movementInfo.t_pos = Position(loc.coord_x, loc.coord_y, loc.coord_z, loc.orientation); // when teleporting onto transport, position is local coords
        if (GenericTransport* transport = map->GetTransport(GetPlayer()->m_teleportTransport))
            if (transport->GetMapId() == loc.mapid)
                found = true;

        // a player joining a transport on another map was sent where the transport stood when the teleport began: if it has
        // left the map during the loading, the player goes back to the previous place. A passenger crossing with its transport
        // keeps it, and the transport reaches the map through the map messages before the end of the arrival
        if (!found && !GetPlayer()->GetTransport() && old_loc.mapid != loc.mapid)
        {
            GetPlayer()->m_teleportTransport = ObjectGuid();
            GetPlayer()->m_movementInfo.ClearTransportData();
            returnHomeFunc();
            return;
        }
    }
    else
        GetPlayer()->Relocate(loc.coord_x, loc.coord_y, loc.coord_z, loc.orientation);
    auto lambda = [playerGuid = GetPlayer()->GetObjectGuid(), loc, old_loc, mEntry, mInstance](Map* map)
    {
        Player* player = ObjectAccessor::FindPlayer(playerGuid, false);
        if (!player)
            return;

        if (GenericTransport* transport = map->GetTransport(player->m_teleportTransport))
        {
            if (transport->GetMapId() == loc.mapid)
            {
                transport->AddPassenger(player, false);
                transport->UpdatePassengerPosition(player);
            }
        }
        player->m_teleportTransport = ObjectGuid();

        player->SendInitialPacketsBeforeAddToMap();
        // the CanEnter checks are done in TeleporTo but conditions may change
        // while the player is in transit, for example the map may get full
        if (!map->Add(player))
        {
            // if player wasn't added to map, reset his map pointer!
            player->ResetMap();

            DETAIL_LOG("WorldSession::HandleMoveWorldportAckOpcode: %s was teleported far but couldn't be added to map "
                " (map:%u, x:%f, y:%f, z:%f) Trying to port him to his previous place..",
                player->GetGuidStr().c_str(), loc.mapid, loc.coord_x, loc.coord_y, loc.coord_z);

            // Teleport to previous place, if cannot be ported back TP to homebind place
            if (!player->TeleportTo(old_loc))
            {
                DETAIL_LOG("WorldSession::HandleMoveWorldportAckOpcode: %s cannot be ported to his previous place, teleporting him to his homebind place...",
                    player->GetGuidStr().c_str());
                player->TeleportToHomebind();
            }
            return;
        }

        // battleground state prepare (in case join to BG), at relogin/tele player not invited
        // only add to bg group and object, if the player was invited (else he entered through command)
        if (player->InBattleGround())
        {
            // cleanup seting if outdated
            if (!mEntry->IsBattleGround())
            {
                // We're not in BG
                player->RemoveBattleGroundQueueIdForInstance(player->GetBattleGroundId());
                player->SetBattleGroundId(0, BATTLEGROUND_TYPE_NONE);
                // reset destination bg team
                player->SetBGTeam(TEAM_NONE);
            }
            // join to bg case
            else if (BattleGround* bg = player->GetBattleGround())
            {
                if (player->IsInvitedForBattleGroundInstance(player->GetBattleGroundId()))
                    bg->AddPlayer(player);
            }
        }

        if (WorldSession* session = player->GetSession())
            if (SessionAnticheatInterface* anticheat = session->GetAnticheat())
                anticheat->Teleport({ loc.coord_x, loc.coord_y, loc.coord_z, loc.orientation });

        player->SendInitialPacketsAfterAddToMap(false);

        // flight fast teleport case
        if (player->InBattleGround())
            player->TaxiFlightInterrupt();
        else
            player->TaxiFlightResume();

        if (mEntry->IsRaid() && mInstance)
        {
            if (time_t timeReset = sMapPersistentStateMgr.GetScheduler().GetResetTimeFor(mEntry->MapID))
            {
                uint32 timeleft = uint32(timeReset - time(nullptr));
                player->SendInstanceResetWarning(mEntry->MapID, timeleft);
            }
        }

        // mount allow check
        if (!map->IsMountAllowed())
            player->RemoveSpellsCausingAura(SPELL_AURA_MOUNTED);

        player->RemoveAurasWithInterruptFlags(AURA_INTERRUPT_FLAG_ENTER_WORLD);

        // honorless target
        if (player->pvpInfo.inPvPEnforcedArea)
            player->CastSpell(player, 2479, TRIGGERED_OLD_TRIGGERED);

        player->ResummonPetTemporaryUnSummonedIfAny();

        // lets process all delayed operations on successful teleport
        player->ProcessDelayedOperations();

        // a teleport takes the client out of the fly mode
        if (player->IsInFlyMode())
            player->SetCanFly(true);

        // notify group after successful teleport
        if (player->GetGroup())
            player->SetGroupUpdateFlag(GROUP_UPDATE_FULL);

        // the group rejoined during the teleport sends its list to all members now that the player is in the world,
        // unless the player has just joined a battleground raid, which sends its own
        if (player->IsGroupListPending())
        {
            player->SetGroupListPending(false);
            if (Group* group = player->GetGroup())
                if (!group->IsBattleGroup())
                    group->SendUpdate();
        }
    };
    if (found)
        lambda(map);
    else
        map->GetMessager().AddMessage(lambda);
}

void WorldSession::HandleMoveTeleportAckOpcode(WorldPacket& recv_data)
{
    DEBUG_LOG("MSG_MOVE_TELEPORT_ACK");

    ObjectGuid guid;

    recv_data >> guid;

    uint32 counter, time;
    recv_data >> counter >> time;
    DEBUG_LOG("Guid: %s", guid.GetString().c_str());
    DEBUG_LOG("Counter %u, time %u", counter, time / IN_MILLISECONDS);

    // the client acknowledges the teleport of its player whatever unit it moves
    if (!_player->IsBeingTeleportedNear())
        return;

    if (guid != _player->GetObjectGuid())
        return;

    m_anticheat->OrderAck(recv_data.GetOpcode(), counter);

    _player->SetSemaphoreTeleportNear(false);

    // the position is the destination since the order, the zone still the one before the teleport
    uint32 old_zone = _player->GetCachedZoneId();

    WorldLocation const& dest = _player->GetTeleportDest();

#ifdef ENABLE_PLAYERBOTS
    // interrupt moving for bot if any
    if (_player->GetPlayerbotAI() && !_player->GetMotionMaster()->empty())
    {
        if (MovementGenerator* movgen = _player->GetMotionMaster()->top())
            movgen->Interrupt(*_player);
    }
#endif

    _player->SetDelayedZoneUpdate(false, 0);

    _player->SetPosition(dest.coord_x, dest.coord_y, dest.coord_z, dest.orientation, true);

#ifdef ENABLE_PLAYERBOTS
    _player->m_movementInfo.ChangePosition(dest.coord_x, dest.coord_y, dest.coord_z, dest.orientation);
#endif

    _player->SetFallInformation(0, dest.coord_z);

    GenericTransport* currentTransport = nullptr;
    if (_player->m_teleportTransport)
        currentTransport = _player->GetMap()->GetTransport(_player->m_teleportTransport);
    if (currentTransport)
        currentTransport->AddPassenger(_player);
    _player->m_teleportTransport = ObjectGuid();

    uint32 newzone, newarea;
    _player->GetZoneAndAreaId(newzone, newarea);

    _player->UpdateZone(newzone, newarea);

    // new zone
    if (old_zone != newzone)
    {
        // honorless target
        if (_player->pvpInfo.inPvPEnforcedArea)
            _player->CastSpell(_player, 2479, TRIGGERED_OLD_TRIGGERED);
    }

#ifdef ENABLE_PLAYERBOTS
    // reset moving for bot if any
    if (_player->GetPlayerbotAI() && !_player->GetMotionMaster()->empty())
    {
        if (MovementGenerator* movgen = _player->GetMotionMaster()->top())
            movgen->Reset(*_player);
    }

    // send MSG_MOVE_TELEPORT to observers around new position
    SendTeleportToObservers(dest.coord_x, dest.coord_y, dest.coord_z, dest.orientation);
#endif

    m_anticheat->Teleport({ dest.coord_x, dest.coord_y, dest.coord_z, dest.orientation });

    // resummon pet
    GetPlayer()->ResummonPetTemporaryUnSummonedIfAny();

    // lets process all delayed operations on successful teleport
    GetPlayer()->ProcessDelayedOperations();

    // a teleport takes the client out of the fly mode
    if (_player->IsInFlyMode())
        _player->SetCanFly(true);
}

void WorldSession::HandleMovementOpcodes(WorldPacket& recv_data)
{
    Opcodes opcode = recv_data.GetOpcode();
    if (!sLog.HasLogFilter(LOG_FILTER_PLAYER_MOVES))
    {
        DEBUG_LOG("WORLD: Received opcode %s (%u, 0x%X)", LookupOpcodeName(opcode), opcode, opcode);
        recv_data.hexlike();
    }

    Unit* mover = _player->GetMover();
    Player* plMover = mover->GetTypeId() == TYPEID_PLAYER ? (Player*)mover : nullptr;

    /* extract packet */
    MovementInfo movementInfo;
    recv_data >> movementInfo;
    /*----------------*/

    if (!ProcessMovementInfo(movementInfo, mover, plMover, recv_data))
        return;

    // CMSG opcode has no handler in client, should not be sent to others.
    // It is sent by client when you jump and hit something on the way up,
    // thus stopping upward movement and causing you to descend sooner.
    if (opcode != CMSG_MOVE_FALL_RESET)
    {
        WorldPacket data(opcode, recv_data.size());
        data << mover->GetPackGUID();         // write guid
        movementInfo.Write(data);                           // write data
        mover->SendMessageToAllWhoSeeMeMove(data, _player->GetObjectGuid());
    }

    // a jump takes the client out of the fly mode
    if (plMover && plMover->IsInFlyMode() && !movementInfo.HasMovementFlag(MOVEFLAG_SWIMMING))
        plMover->SetCanFly(true);
}

void WorldSession::HandleForceSpeedChangeAckOpcodes(WorldPacket& recv_data)
{
    uint16 opcode = recv_data.GetOpcode();
    DEBUG_LOG("WORLD: Received %s (%u, 0x%X) opcode", recv_data.GetOpcodeName(), opcode, opcode);

    /* extract packet */
    ObjectGuid guid;
    uint32 counter;
    MovementInfo movementInfo;
    float  newspeed;

    recv_data >> guid;
    recv_data >> counter;
    recv_data >> movementInfo;
    recv_data >> newspeed;

    // we must inform the anticheat even if it is not for the mover, as it will affect pets
    m_anticheat->OrderAck(opcode, counter);
    /*----------------*/

    Unit* mover = _player->GetMover();

    // the client acknowledges an order with the guid of its unit, also of a unit it no longer moves: only the mover is moved
    bool const forMover = guid == mover->GetObjectGuid();

    // the client applies the order even when the movement it sends is refused
    bool const movementAccepted = forMover && ProcessMovementInfo(movementInfo, mover, _player, recv_data);

    // Process anticheat checks, remember client-side speed ...
    // for every ack of the mover: its client has the new speed even when the movement is refused
    if (forMover && _player->IsSelfMover() && !m_anticheat->SpeedChangeAck(movementInfo, recv_data, newspeed))
        return;

    // client ACK send one packet for mounted/run case and need skip all except last from its
    // in other cases anti-cheat check can be fail in false case
    UnitMoveType move_type;
    UnitMoveType force_move_type;

    static char const* move_type_name[MAX_MOVE_TYPE] = {  "Walk", "Run", "RunBack", "Swim", "SwimBack", "TurnRate" };

    switch (opcode)
    {
        case CMSG_FORCE_WALK_SPEED_CHANGE_ACK:          move_type = MOVE_WALK;          force_move_type = MOVE_WALK;        break;
        case CMSG_FORCE_RUN_SPEED_CHANGE_ACK:           move_type = MOVE_RUN;           force_move_type = MOVE_RUN;         break;
        case CMSG_FORCE_RUN_BACK_SPEED_CHANGE_ACK:      move_type = MOVE_RUN_BACK;      force_move_type = MOVE_RUN_BACK;    break;
        case CMSG_FORCE_SWIM_SPEED_CHANGE_ACK:          move_type = MOVE_SWIM;          force_move_type = MOVE_SWIM;        break;
        case CMSG_FORCE_SWIM_BACK_SPEED_CHANGE_ACK:     move_type = MOVE_SWIM_BACK;     force_move_type = MOVE_SWIM_BACK;   break;
        case CMSG_FORCE_TURN_RATE_CHANGE_ACK:           move_type = MOVE_TURN_RATE;     force_move_type = MOVE_TURN_RATE;   break;
        default:
            sLog.outError("WorldSession::HandleForceSpeedChangeAck: Unknown move type opcode: %u", opcode);
            return;
    }

    // anticheat already guarantees correct order of acks, no checks to be done here
    auto& moveTypeVector = _player->m_forcedSpeedChanges[force_move_type];
    auto itr = std::find_if(moveTypeVector.begin(), moveTypeVector.end(), [counter, guid](ForcedSpeedChange const& i) -> bool
    {
        return i.counter == counter && i.guid == guid;
    });
    Unit* target = nullptr;
    if (itr != moveTypeVector.end())
    {
        // FLT_EPSILON might end up not being enough for check vs client
        if (std::fabs(newspeed - (itr->rate * baseMoveSpeed[force_move_type])) > FLT_EPSILON)
        {
            BASIC_LOG("Player %s from account id %u kicked for incorrect speed (must be %f instead %f)",
                _player->GetName(), _player->GetSession()->GetAccountId(), itr->rate * baseMoveSpeed[force_move_type], newspeed);
            _player->GetSession()->KickPlayer();
            return;
        }

        // the unit may have left the map since the order was sent: the order is removed all the same
        target = _player;
        if (guid != _player->GetObjectGuid())
            target = _player->IsInWorld() ? _player->GetMap()->GetUnit(guid) : nullptr;
        if (target)
            target->ApplySpeedRate(itr->moveType, itr->rate);
        moveTypeVector.erase(itr);
    }
    else // ack not found, kick player
    {
        BASIC_LOG("Player %s from account id %u kicked for unknown %s (counter %u, %s)",
            _player->GetName(), _player->GetSession()->GetAccountId(), recv_data.GetOpcodeName(), counter, guid.GetString().c_str());
        _player->GetSession()->KickPlayer();
        return;
    }

    if (!target)
        return;

    // a refused movement, or one sent for a unit the client does not move, is not relayed: the observers get the server position
    if (!movementAccepted)
        movementInfo = target->m_movementInfo;

    // only broadcast after speed is applied and validated
    const SpeedOpcodePair& speedOpcodes = SetSpeed2Opc_table[move_type];
    WorldPacket data(speedOpcodes[2], 18);
    data << guid.WriteAsPacked();
    data << movementInfo;
    data << newspeed;
    target->SendMessageToAllWhoSeeMeMove(data, _player->GetObjectGuid());
}

void WorldSession::HandleSetActiveMoverOpcode(WorldPacket& recv_data)
{
    DEBUG_LOG("WORLD: Received opcode CMSG_SET_ACTIVE_MOVER");

    ObjectGuid guid;
    recv_data >> guid;

    m_anticheat->Movement(_player->GetMover()->m_movementInfo, recv_data);

    if (_player->GetMover()->GetObjectGuid() != guid)
    {
        sLog.outError("HandleSetActiveMoverOpcode: incorrect mover guid: mover is %s and should be %s",
                      _player->GetMover()->GetGuidStr().c_str(), guid.GetString().c_str());
    }
}

void WorldSession::HandleMoveNotActiveMoverOpcode(WorldPacket& recv_data)
{
    DEBUG_LOG("WORLD: Received opcode CMSG_MOVE_NOT_ACTIVE_MOVER");
    recv_data.hexlike();

    ObjectGuid old_mover_guid;
    MovementInfo mi;

    recv_data >> old_mover_guid;
    recv_data >> mi;

    // The client sends it for its own player only, when it stops moving it
    if (old_mover_guid != _player->GetObjectGuid())
        return;

    if (_player->IsClientControlled(_player) && _player->GetMover() && _player->GetMover()->GetObjectGuid() == old_mover_guid)
    {
        sLog.outError("HandleMoveNotActiveMover: incorrect mover guid: mover is %s and should be %s instead of %s",
                      _player->GetMover()->GetGuidStr().c_str(),
                      _player->GetGuidStr().c_str(),
                      old_mover_guid.GetString().c_str());
        recv_data.rpos(recv_data.wpos());                   // prevent warnings spam
        return;
    }

    // The client has stopped its player without telling the other clients
    _player->ApplyClientStop();
}

void WorldSession::HandleMountSpecialAnimOpcode(WorldPacket& /*recvdata*/)
{
    // DEBUG_LOG("WORLD: Received opcode CMSG_MOUNTSPECIAL_ANIM");

    WorldPacket data(SMSG_MOUNTSPECIAL_ANIM, 8);
    data << GetPlayer()->GetObjectGuid();

    GetPlayer()->SendMessageToSet(data, false);
}

void WorldSession::HandleMoveKnockBackAck(WorldPacket& recv_data)
{
    DEBUG_LOG("CMSG_MOVE_KNOCK_BACK_ACK");

    Unit* mover = _player->GetMover();

    // ignore, waiting processing in WorldSession::HandleMoveWorldportAckOpcode and WorldSession::HandleMoveTeleportAck
    if (mover->IsPlayer() && static_cast<Player*>(mover)->IsBeingTeleported())
    {
        recv_data.rpos(recv_data.wpos());                   // prevent warnings spam
        return;
    }

    ObjectGuid guid;
    uint32 counter;
    MovementInfo movementInfo;

    recv_data >> guid;
    recv_data >> counter;
    recv_data >> movementInfo;

    m_anticheat->OrderAck(recv_data.GetOpcode(), counter);

    if (!ProcessMovementInfo(movementInfo, mover, _player, recv_data))
        return;

    if (mover->IsPlayer() && static_cast<Player*>(mover)->IsFreeFlying())
        mover->SetCanFly(true);

    WorldPacket data(MSG_MOVE_KNOCK_BACK, recv_data.size() + 15);
    data << mover->GetPackGUID();
    data << movementInfo;
    data << movementInfo.jump.cosAngle;
    data << movementInfo.jump.sinAngle;
    data << movementInfo.jump.xyspeed;
    data << movementInfo.jump.zspeed;
    mover->SendMessageToAllWhoSeeMeMove(data, _player->GetObjectGuid());
}

void WorldSession::SendKnockBack(Unit* who, float angle, float horizontalSpeed, float verticalSpeed)
{
    GetPlayer()->SetLaunched(true);
    float vsin = sin(angle);
    float vcos = cos(angle);

    uint32 const counter = GetOrderCounter();
    WorldPacket data(SMSG_MOVE_KNOCK_BACK, 9 + 4 + 4 + 4 + 4 + 4);
    data << who->GetPackGUID();
    data << counter;
    data << float(vcos);                                // x direction
    data << float(vsin);                                // y direction
    data << float(horizontalSpeed);                     // Horizontal speed
    data << float(-verticalSpeed);                      // Z Movement speed (vertical)
    SendPacket(data);
    m_anticheat->OrderSent(data.GetOpcode(), counter);
    IncrementOrderCounter();

    m_anticheat->KnockBack(horizontalSpeed, -verticalSpeed, vcos, vsin);
}

#ifdef ENABLE_PLAYERBOTS
void WorldSession::SendTeleportToObservers(float x, float y, float z, float orientation)
{
    WorldPacket data(MSG_MOVE_TELEPORT, 64);
    data << _player->GetPackGUID();
    // copy move info to change position to where player is teleporting
    MovementInfo moveInfo = _player->m_movementInfo;
    moveInfo.ChangePosition(x, y, z, orientation);
    data << moveInfo;
    _player->SendMessageToSetExcept(data, _player);
}
#endif

void WorldSession::HandleMoveFlagChangeOpcode(WorldPacket& recv_data)
{
    DEBUG_LOG("%s", recv_data.GetOpcodeName());

    ObjectGuid guid;
    uint32 counter;
    MovementInfo movementInfo;
    uint32 isApplied;

    recv_data >> guid;
    recv_data >> counter;
    recv_data >> movementInfo;
    recv_data >> isApplied;

    m_anticheat->OrderAck(recv_data.GetOpcode(), counter);

    Unit* mover = _player->GetMover();

    if (!ProcessMovementInfo(movementInfo, mover, _player, recv_data))
        return;

    Opcodes response = MSG_NULL_ACTION;

    switch (recv_data.GetOpcode())
    {
        case CMSG_MOVE_HOVER_ACK: response = MSG_MOVE_HOVER; break;
        case CMSG_MOVE_FEATHER_FALL_ACK: response = MSG_MOVE_FEATHER_FALL; break;
        case CMSG_MOVE_WATER_WALK_ACK: response = MSG_MOVE_WATER_WALK; break;
        default: response = MSG_NULL_ACTION; break;
    }

    WorldPacket data(response, 8);
    data << guid.WriteAsPacked();
    data << movementInfo;
    mover->SendMessageToAllWhoSeeMeMove(data, _player->GetObjectGuid());
}

void WorldSession::HandleMoveRootAck(WorldPacket& recv_data)
{
    DEBUG_LOG("WORLD: Received opcode %s", recv_data.GetOpcodeName());
    // Pre-Wrath: broadcast root
    ObjectGuid guid;
    uint32 counter;
    MovementInfo movementInfo;
    recv_data >> guid;
    recv_data >> counter;
    recv_data >> movementInfo;

    Opcodes opcode = recv_data.GetOpcode();
    m_anticheat->OrderAck(opcode, counter);

    Unit* mover = _player->GetMover();

    // the client acknowledges the root of its player whatever unit it moves: the root flag alone follows the root state
    // of the server
    if (mover != _player && guid == _player->GetObjectGuid())
    {
        if (_player->IsImmobilizedState())
        {
            _player->m_movementInfo.RemoveMovementFlag(movementFlagsMask);
            _player->m_movementInfo.AddMovementFlag(MOVEFLAG_ROOT);
        }
        else
            _player->m_movementInfo.RemoveMovementFlag(MOVEFLAG_ROOT);
        return;
    }

    if (mover->GetObjectGuid() != guid)
        return;

    if (opcode == CMSG_FORCE_MOVE_UNROOT_ACK) // unroot case
    {
        if (!mover->m_movementInfo.HasMovementFlag(MOVEFLAG_ROOT))
            return;
    }
    else // root case
    {
        if (mover->m_movementInfo.HasMovementFlag(MOVEFLAG_ROOT))
            return;
    }

    if (!ProcessMovementInfo(movementInfo, mover, _player, recv_data))
    {
        // a refused move still answers the order: the root flag alone follows the root state of the server
        if (mover->IsImmobilizedState())
        {
            mover->m_movementInfo.RemoveMovementFlag(movementFlagsMask);
            mover->m_movementInfo.AddMovementFlag(MOVEFLAG_ROOT);
        }
        else
            mover->m_movementInfo.RemoveMovementFlag(MOVEFLAG_ROOT);
        return;
    }

    WorldPacket data(opcode == CMSG_FORCE_MOVE_UNROOT_ACK ? MSG_MOVE_UNROOT : MSG_MOVE_ROOT);
    data << guid.WriteAsPacked();
    data << movementInfo;
    mover->SendMessageToAllWhoSeeMeMove(data, _player->GetObjectGuid());
}

void WorldSession::HandleSummonResponseOpcode(WorldPacket& recv_data)
{
    if (!_player->IsAlive() || _player->IsInCombat())
        return;

    ObjectGuid summonerGuid;
    recv_data >> summonerGuid;

    _player->SummonIfPossible(true, summonerGuid);
}

bool WorldSession::VerifyMovementInfo(MovementInfo const& movementInfo, Unit* mover, bool unroot) const
{
    // ignore wrong guid (player attempt cheating own session for not own guid possible...)
    if (mover->GetObjectGuid() != _player->GetMover()->GetObjectGuid())
        return false;

    if (!MaNGOS::IsValidMapCoord(movementInfo.GetPos().x, movementInfo.GetPos().y, movementInfo.GetPos().z, movementInfo.GetPos().o))
        return false;

    // rooted mover sent packet without root or moving AND root - ignore, due to client crash possibility
    if (!unroot)
        if (mover->IsRooted() && (!movementInfo.HasMovementFlag(MOVEFLAG_ROOT) || movementInfo.HasMovementFlag(MOVEFLAG_MASK_MOVING)))
            return false;

    if (movementInfo.HasMovementFlag(MOVEFLAG_ONTRANSPORT))
    {
        // transports size limited
        if (std::fabs(movementInfo.GetTransportPos().x) > 100.0f || std::fabs(movementInfo.GetTransportPos().y) > 100.0f || std::fabs(movementInfo.GetTransportPos().z) > 100.0f)
            return false;

        if (!MaNGOS::IsValidMapCoord(movementInfo.GetPos().x + movementInfo.GetTransportPos().x, movementInfo.GetPos().y + movementInfo.GetTransportPos().y,
                                     movementInfo.GetPos().z + movementInfo.GetTransportPos().z, movementInfo.GetPos().o + movementInfo.GetTransportPos().o))
        {
            return false;
        }
    }

    return true;
}

void WorldSession::HandleMoverRelocation(MovementInfo& movementInfo)
{
    SynchronizeMovement(movementInfo);

    Unit* mover = _player->GetMover();

    if (Player* plMover = mover->GetTypeId() == TYPEID_PLAYER ? (Player*)mover : nullptr)
    {
        plMover->m_movementInfo = movementInfo;
        if (plMover->m_movementInfo.HasMovementFlag(MOVEFLAG_ONTRANSPORT))
        {
            if (!plMover->m_transport)
                if (GenericTransport* transport = plMover->GetMap()->GetTransport(movementInfo.GetTransportGuid()))
                    transport->AddPassenger(plMover);
        }
        else if (plMover->m_transport)               // if we were on a transport, leave
        {
            plMover->m_transport->RemovePassenger(plMover);
            plMover->m_transport = nullptr;
            plMover->m_movementInfo.ClearTransportData();
        }

        plMover->SetPosition(movementInfo.GetPos().x, movementInfo.GetPos().y, movementInfo.GetPos().z, movementInfo.GetPos().o);

        if (movementInfo.GetPos().z < -500.0f)
        {
            if (plMover->GetBattleGround()
                    && plMover->GetBattleGround()->HandlePlayerUnderMap(_player))
            {
                // do nothing, the handle already did if returned true
            }
            else
            {
                // NOTE: this is actually called many times while falling
                // even after the player has been teleported away
                // TODO: discard movement packets after the player is rooted
                if (plMover->IsAlive())
                {
                    plMover->EnvironmentalDamage(DAMAGE_FALL_TO_VOID, plMover->GetMaxHealth());
                    // pl can be alive if GM/etc
                    if (!plMover->IsAlive())
                    {
                        // change the death state to CORPSE to prevent the death timer from
                        // starting in the next player update
                        plMover->KillPlayer();
                        plMover->BuildPlayerRepop();
                    }
                }

                // cancel the death timer here if started
                plMover->RepopAtGraveyard();
            }
        }
    }
    else                                                    // creature charmed
    {
        if (mover->IsInWorld())
        {
            // the creature keeps the movement state its client sends, as a player does, while both place it on the same transport
            if (movementInfo.GetTransportGuid() == mover->m_movementInfo.GetTransportGuid())
                mover->m_movementInfo = movementInfo;

            mover->GetMap()->CreatureRelocation((Creature*)mover, movementInfo.GetPos().x, movementInfo.GetPos().y, movementInfo.GetPos().z, movementInfo.GetPos().o);
        }
    }
}

void WorldSession::HandleMoveTimeSkippedOpcode(WorldPacket& recv_data)
{
    /*  WorldSession::Update( WorldTimer::getMSTime() );*/
    DEBUG_LOG("WORLD: Received opcode CMSG_MOVE_TIME_SKIPPED");

    ObjectGuid guid;
    uint32 timeSkipped;
    recv_data >> guid;
    recv_data >> timeSkipped;

    Unit* mover = _player->GetMover();

    // Ignore updates not for current player
    if (mover == nullptr || guid != mover->GetObjectGuid())
        return;

    mover->m_movementInfo.stime += timeSkipped;
    mover->m_movementInfo.ctime += timeSkipped;
    m_anticheat->TimeSkipped(guid, timeSkipped);

    // Send to other players
    WorldPacket data(MSG_MOVE_TIME_SKIPPED, 16);
    data << mover->GetPackGUID();
    data << timeSkipped;
    mover->SendMessageToSetExcept(data, _player);
}

bool WorldSession::ProcessMovementInfo(MovementInfo& movementInfo, Unit* mover, Player* plMover, WorldPacket& recv_data)
{
    // a character controlled by another unit is not moved by its own client, not even by its acknowledgements
    if (_player->HasCharmer())
        return false;

    if (plMover && plMover->IsBeingTeleported())
        return false;

    if (!VerifyMovementInfo(movementInfo, mover, recv_data.GetOpcode() == CMSG_FORCE_MOVE_UNROOT_ACK))
        return false;

    if (!mover->movespline->Finalized())
        return false;

    // fall damage generation (ignore in flight case that can be triggered also at lags in moment teleportation to another map).
    if (recv_data.GetOpcode() == MSG_MOVE_FALL_LAND && plMover && !plMover->IsTaxiFlying())
        plMover->HandleFall(movementInfo);

    if (!m_anticheat->Movement(movementInfo, recv_data))
        return false;

    if (movementInfo.GetMovementFlags() & MOVEFLAG_MASK_MOVING_OR_TURN)
    {
        if (mover->IsSitState())
            mover->SetStandState(UNIT_STAND_STATE_STAND);
        mover->HandleEmoteState(0);
    }

    /* process position-change */
    HandleMoverRelocation(movementInfo);

    // just landed from a knockback? update status
    if (plMover && plMover->IsLaunched() && (recv_data.GetOpcode() == MSG_MOVE_FALL_LAND || recv_data.GetOpcode() == MSG_MOVE_START_SWIM))
        plMover->SetLaunched(false);

    if (plMover && recv_data.GetOpcode() != CMSG_MOVE_KNOCK_BACK_ACK)
        plMover->UpdateFallInformationIfNeed(movementInfo, recv_data.GetOpcode());

    return true;
}
