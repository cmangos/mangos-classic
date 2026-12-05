/* This file is part of the ScriptDev2 Project. See AUTHORS file for Copyright information
 * This program is free software licensed under GPL version 2
 * Please see the included DOCS/LICENSE.TXT for more information */

/* ScriptData
SDName: FollowerAI
SD%Complete: 60
SDComment: This AI is under development
SDCategory: Npc
EndScriptData */

#include "AI/ScriptDevAI/include/sc_common.h"
#include "follower_ai.h"

const float MAX_PLAYER_DISTANCE = 100.0f;

enum
{
    POINT_COMBAT_START  = 0xFFFFFF
};

FollowerAI::FollowerAI(Creature* creature) : FollowerAI(creature, 0)
{
}

FollowerAI::FollowerAI(Creature* creature, uint32 combatActions) : ScriptedAI(creature, combatActions),
    m_updateFollowTimer(2500),
    m_followState(STATE_FOLLOW_NONE),
    m_questForFollow(nullptr)
{
}

// This part provides assistance to a player that are attacked by pWho, even if out of normal aggro range
// It will cause m_creature to attack pWho that are attacking _any_ player (which has been confirmed may happen also on offi)
bool FollowerAI::AssistPlayerInCombat(Unit* who)
{
    if (!HasFollowState(STATE_FOLLOW_INPROGRESS))
        return false;

    if (!who->GetVictim())
        return false;

    // experimental (unknown) flag not present
    if (!(m_creature->GetCreatureInfo()->HasFlag(CreatureTypeFlags::CAN_ASSIST)))
        return false;

    // unit state prevents (similar check is done in CanInitiateAttack which also include checking unit_flags. We skip those here)
    if (m_creature->hasUnitState(UNIT_STAT_STUNNED | UNIT_STAT_FEIGN_DEATH | UNIT_STAT_CONFUSED | UNIT_STAT_FLEEING))
        return false;

    // victim of pWho is not a player
    if (!who->GetVictim()->GetBeneficiaryPlayer())
        return false;

    // never attack friendly
    if (!m_creature->CanAttackNow(who))
        return false;

    // too far away and no free sight?
    if (m_creature->IsWithinDistInMap(who, MAX_PLAYER_DISTANCE) && m_creature->IsWithinLOSInMap(who))
    {
        // already fighting someone?
        if (!m_creature->GetVictim())
        {
            AttackStart(who);
            return true;
        }
        m_creature->EngageInCombatWith(who);
        return true;
    }

    return false;
}

void FollowerAI::JustDied(Unit* /*killer*/)
{
    if (!HasFollowState(STATE_FOLLOW_INPROGRESS) || !m_leaderGuid || !m_questForFollow)
        return;

    // TODO: need a better check for quests with time limit.
    if (Player* player = GetLeaderForFollower())
    {
        if (Group* group = player->GetGroup())
        {
            for (GroupReference* ref = group->GetFirstMember(); ref != nullptr; ref = ref->next())
            {
                if (Player* member = ref->getSource())
                {
                    if (member->GetQuestStatus(m_questForFollow->GetQuestId()) == QUEST_STATUS_INCOMPLETE)
                        member->FailQuest(m_questForFollow->GetQuestId());
                }
            }
        }
        else
        {
            if (player->GetQuestStatus(m_questForFollow->GetQuestId()) == QUEST_STATUS_INCOMPLETE)
                player->FailQuest(m_questForFollow->GetQuestId());
        }
    }
}

void FollowerAI::CorpseRemoved(uint32& /*respawnDelay*/)
{
    m_followState = STATE_FOLLOW_NONE;

    if (!IsCombatMovement())
        SetCombatMovement(true);
}

void FollowerAI::EnterEvadeMode()
{
    if (IsReturningHome())
        return;

    ResetTimersOnEvade();
    m_creature->RemoveAllAurasOnEvade();
    m_creature->CombatStopWithPets(true);

    if (HasFollowState(STATE_FOLLOW_INPROGRESS))
    {
        debug_log("SD2: FollowerAI left combat, returning to CombatStartPosition.");

        if (m_creature->GetMotionMaster()->GetCurrentMovementGeneratorType() == CHASE_MOTION_TYPE)
        {
            Position pos;
            m_creature->GetCombatStartPosition(pos);
            m_creature->GetMotionMaster()->MovePoint(POINT_COMBAT_START, pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ());
        }

        // a follower never runs home, which clears it: its next fight records its own start
        m_creature->SetCombatStartPosition(Position());
    }
    else
    {
        if (m_creature->IsAlive())
            m_creature->GetMotionMaster()->MoveTargetedHome(true, true);
    }

    m_creature->SetLootRecipient(nullptr);

    Reset();
}

void FollowerAI::UpdateAI(const uint32 diff)
{
    if (HasFollowState(STATE_FOLLOW_INPROGRESS) && !m_creature->GetVictim())
    {
        if (m_updateFollowTimer < diff)
        {
            if (HasFollowState(STATE_FOLLOW_COMPLETE) && !HasFollowState(STATE_FOLLOW_POSTEVENT))
            {
                debug_log("SD2: FollowerAI is set completed, despawns.");
                m_creature->ForcedDespawn();
                return;
            }

            bool isMaxRangeExceeded = true;

            if (Player* player = GetLeaderForFollower())
            {
                if (HasFollowState(STATE_FOLLOW_RETURNING))
                {
                    debug_log("SD2: FollowerAI is returning to leader.");

                    RemoveFollowState(STATE_FOLLOW_RETURNING);
                    m_creature->GetMotionMaster()->MoveFollow(player, PET_FOLLOW_DIST, PET_FOLLOW_ANGLE);
                    return;
                }

                if (Group* pGroup = player->GetGroup())
                {
                    for (GroupReference* ref = pGroup->GetFirstMember(); ref != nullptr; ref = ref->next())
                    {
                        Player* member = ref->getSource();

                        if (member && m_creature->IsWithinDistInMap(member, MAX_PLAYER_DISTANCE))
                        {
                            isMaxRangeExceeded = false;
                            break;
                        }
                    }
                }
                else
                {
                    if (m_creature->IsWithinDistInMap(player, MAX_PLAYER_DISTANCE))
                        isMaxRangeExceeded = false;
                }
            }

            if (isMaxRangeExceeded)
            {
                debug_log("SD2: FollowerAI failed because player/group was to far away or not found");
                m_creature->ForcedDespawn();
                return;
            }

            m_updateFollowTimer = 1000;
        }
        else
            m_updateFollowTimer -= diff;
    }

    UpdateFollowerAI(diff);
}

void FollowerAI::UpdateFollowerAI(const uint32 diff)
{
    ScriptedAI::UpdateAI(diff);
}

void FollowerAI::MovementInform(uint32 motionType, uint32 pointId)
{
    if (motionType != POINT_MOTION_TYPE || !HasFollowState(STATE_FOLLOW_INPROGRESS))
        return;

    if (pointId == POINT_COMBAT_START)
    {
        if (GetLeaderForFollower())
        {
            if (!HasFollowState(STATE_FOLLOW_PAUSED))
                AddFollowState(STATE_FOLLOW_RETURNING);
        }
        else
            m_creature->ForcedDespawn();
    }
}

void FollowerAI::StartFollow(Player* leader, uint32 factionForFollower, const Quest* quest)
{
    if (m_creature->GetVictim())
    {
        debug_log("SD2: FollowerAI attempt to StartFollow while in combat.");
        return;
    }

    if (HasFollowState(STATE_FOLLOW_INPROGRESS))
    {
        script_error_log("FollowerAI attempt to StartFollow while already following.");
        return;
    }

    // set variables
    m_leaderGuid = leader->GetObjectGuid();

    if (factionForFollower)
        m_creature->SetFactionTemporary(factionForFollower, TEMPFACTION_RESTORE_RESPAWN);

    m_questForFollow = quest;

    if (m_creature->GetMotionMaster()->GetCurrentMovementGeneratorType() == WAYPOINT_MOTION_TYPE)
    {
        m_creature->GetMotionMaster()->Clear();
        m_creature->GetMotionMaster()->MoveIdle();
        debug_log("SD2: FollowerAI start with WAYPOINT_MOTION_TYPE, set to MoveIdle.");
    }

    m_creature->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);

    AddFollowState(STATE_FOLLOW_INPROGRESS);

    m_creature->GetMotionMaster()->MoveFollow(leader, PET_FOLLOW_DIST, PET_FOLLOW_ANGLE);

    debug_log("SD2: FollowerAI start follow %s (Guid %s)", leader->GetName(), m_leaderGuid.GetString().c_str());
}

Player* FollowerAI::GetLeaderForFollower()
{
    if (Player* leader = m_creature->GetMap()->GetPlayer(m_leaderGuid))
    {
        if (leader->IsAlive())
            return leader;
        if (Group* group = leader->GetGroup())
        {
            for (GroupReference* ref = group->GetFirstMember(); ref != nullptr; ref = ref->next())
            {
                Player* member = ref->getSource();

                if (member && member->IsAlive() && m_creature->IsWithinDistInMap(member, MAX_PLAYER_DISTANCE))
                {
                    debug_log("SD2: FollowerAI GetLeader changed and returned new leader.");
                    m_leaderGuid = member->GetObjectGuid();
                    return member;
                }
            }
        }
    }

    debug_log("SD2: FollowerAI GetLeader can not find suitable leader.");
    return nullptr;
}

void FollowerAI::SetFollowComplete(bool withEndEvent)
{
    if (m_creature->GetMotionMaster()->GetCurrentMovementGeneratorType() == FOLLOW_MOTION_TYPE)
    {
        m_creature->StopMoving();
        m_creature->GetMotionMaster()->Clear();
        m_creature->GetMotionMaster()->MoveIdle();
    }

    if (withEndEvent)
        AddFollowState(STATE_FOLLOW_POSTEVENT);
    else
    {
        if (HasFollowState(STATE_FOLLOW_POSTEVENT))
            RemoveFollowState(STATE_FOLLOW_POSTEVENT);
    }

    AddFollowState(STATE_FOLLOW_COMPLETE);
}

void FollowerAI::SetFollowPaused(bool paused)
{
    if (!HasFollowState(STATE_FOLLOW_INPROGRESS) || HasFollowState(STATE_FOLLOW_COMPLETE))
        return;

    if (paused)
    {
        AddFollowState(STATE_FOLLOW_PAUSED);

        if (m_creature->GetMotionMaster()->GetCurrentMovementGeneratorType() == FOLLOW_MOTION_TYPE)
        {
            m_creature->StopMoving();
            m_creature->GetMotionMaster()->Clear();
            m_creature->GetMotionMaster()->MoveIdle();
        }
    }
    else
    {
        RemoveFollowState(STATE_FOLLOW_PAUSED);

        if (Player* leader = GetLeaderForFollower())
            m_creature->GetMotionMaster()->MoveFollow(leader, PET_FOLLOW_DIST, PET_FOLLOW_ANGLE);
    }
}
