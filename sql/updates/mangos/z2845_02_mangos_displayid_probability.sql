ALTER TABLE db_version CHANGE COLUMN required_z2845_01_mangos_drop_other_gender required_z2845_02_mangos_displayid_probability bit;

-- creature_template models and probabilities from the Era 1.15.9 client cache
-- probabilities are weights, chance = value / sum, only zeros = always the first model (needs the core with z2845, older cores show the model of creature 1 for these)
-- 553 creatures with other probabilities, 1 with another model

-- not changed, these models do not exist in the 1.12 DBC, the core reports an error and shows the model of creature 1
-- 5683 Comar Villard: ours 3989, Era 105304
-- 8324 Atal'ai Skeleton: ours 7555, Era 119783
-- 15510 Fankriss the Unyielding: ours 15743, Era 125331
-- 15537 Anubisath Warrior: ours 15545, Era 125334
-- 15621 Yauj Brood: ours 11105, Era 125330
-- 15622 Vekniss Borer: ours 6633, Era 125329

-- not changed, changed by Blizzard after 1.13
-- 8479 Kalaran Windblade: ours 7820, Era 4833 (Velarok Windblade)
-- 14721 Field Marshal Afrasiabi: ours 14733, Era 12923 (Field Marshal Stonebridge)

-- not changed, screenshots from 2006 and 2007 show the own banners of Frostwolf and Stormpike
-- 14751 Frostwolf Battle Standard: ours 14782, Era 14542
-- 14752 Stormpike Battle Standard: ours 14783, Era 14541


-- other model
UPDATE creature_template SET DisplayId1=11686 WHERE Entry=7186; -- A, was 169

-- other probabilities
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=38; -- Defias Thug, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=68; -- Stormwind City Guard, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=94; -- Defias Cutpurse, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=95; -- Defias Smuggler, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=116; -- Defias Bandit, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=121; -- Defias Pathstalker, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=122; -- Defias Highwayman, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=215; -- Defias Night Runner, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=218; -- Grave Robber, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=449; -- Defias Knuckleduster, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=450; -- Defias Renegade Mage, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=474; -- Defias Rogue Wizard, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=481; -- Defias Footpad, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=504; -- Defias Trapper, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=589; -- Defias Pillager, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=590; -- Defias Looter, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=594; -- Defias Henchman, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=598; -- Defias Miner, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=619; -- Defias Conjurer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=634; -- Defias Overseer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=636; -- Defias Blackguard, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=638; -- Goblin Mercenary, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=657; -- Defias Pirate, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=721; -- Rabbit, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=9, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=727; -- Ironforge Mountaineer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=824; -- Defias Digger, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=2, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=853; -- Coldridge Mountaineer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=861; -- Stonard Scout, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=862; -- Stonard Explorer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=863; -- Stonard Hunter, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=864; -- Stonard Orc, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=866; -- Stonard Grunt, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=909; -- Defias Night Blade, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=910; -- Defias Enchanter, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1064; -- Grom'gol Grunt, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1423; -- Stormwind Guard, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1506; -- Scarlet Convert, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1507; -- Scarlet Initiate, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1532; -- Wandering Spirit, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1535; -- Scarlet Warrior, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1536; -- Scarlet Missionary, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1537; -- Scarlet Zealot, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1538; -- Scarlet Friar, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1539; -- Scarlet Neophyte, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1540; -- Scarlet Vanguard, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1562; -- Bloodsail Mage, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1563; -- Bloodsail Swashbuckler, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1564; -- Bloodsail Warlock, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1565; -- Bloodsail Sea Dog, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1642; -- Northshire Guard, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1653; -- Bloodsail Elder Magus, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1660; -- Scarlet Bodyguard, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1726; -- Defias Magician, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1727; -- Defias Worker, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1729; -- Defias Evoker, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1732; -- Defias Squallshaper, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1836; -- Scarlet Cavalier, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1867; -- Dalaran Apprentice, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=3, DisplayIdProbability2=3, DisplayIdProbability3=1, DisplayIdProbability4=1 WHERE Entry=1888; -- Dalaran Watcher, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=3, DisplayIdProbability2=3, DisplayIdProbability3=1, DisplayIdProbability4=1 WHERE Entry=1889; -- Dalaran Wizard, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1912; -- Dalaran Protector, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1913; -- Dalaran Warder, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=3, DisplayIdProbability2=3, DisplayIdProbability3=1, DisplayIdProbability4=1 WHERE Entry=1914; -- Dalaran Mage, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=3, DisplayIdProbability2=3, DisplayIdProbability3=1, DisplayIdProbability4=1 WHERE Entry=1915; -- Dalaran Conjuror, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1920; -- Dalaran Spellscribe, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=2, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=1933; -- Sheep, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2087; -- [UNUSED] Ambermill Citizen, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2240; -- Syndicate Footpad, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2241; -- Syndicate Thief, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2242; -- Syndicate Spy, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2243; -- Syndicate Sentry, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2244; -- Syndicate Shadow Mage, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2245; -- Syndicate Saboteur, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2246; -- Syndicate Assassin, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2247; -- Syndicate Enforcer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2260; -- Syndicate Rogue, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2261; -- Syndicate Watchman, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2264; -- Hillsbrad Tailor, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2267; -- Hillsbrad Peasant, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2271; -- Dalaran Shield Guard, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2272; -- Dalaran Theurgist, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2318; -- Argus Shadow Mage, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2319; -- Syndicate Wizard, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2336; -- Dark Strand Fanatic, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2337; -- Dark Strand Voidcaller, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2338; -- Twilight Disciple, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=3, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2344; -- Dun Garok Mountaineer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2345; -- Dun Garok Rifleman, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2346; -- Dun Garok Priest, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2358; -- Dalaran Summoner, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2386; -- Southshore Guard, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2405; -- Tarren Mill Deathguard, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2434; -- Shadowy Assassin, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2552; -- Witherbark Troll, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2553; -- Witherbark Shadowcaster, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2554; -- Witherbark Axe Thrower, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2555; -- Witherbark Witch Doctor, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2556; -- Witherbark Headhunter, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2557; -- Witherbark Shadow Hunter, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2558; -- Witherbark Berserker, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2581; -- Dabyrie Militia, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2582; -- Dabyrie Laborer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2583; -- Stromgarde Troll Hunter, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2584; -- Stromgarde Defender, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2585; -- Stromgarde Vindicator, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2587; -- Syndicate Pathstalker, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2588; -- Syndicate Prowler, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2589; -- Syndicate Mercenary, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2590; -- Syndicate Conjuror, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2591; -- Syndicate Magus, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2621; -- Hammerfall Guardian, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2636; -- Blackwater Deckhand, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2639; -- Vilebranch Axe Thrower, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2640; -- Vilebranch Witch Doctor, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2641; -- Vilebranch Headhunter, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2642; -- Vilebranch Shadowcaster, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2643; -- Vilebranch Berserker, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2644; -- Vilebranch Hideskinner, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2645; -- Vilebranch Shadow Hunter, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2646; -- Vilebranch Blood Drinker, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2647; -- Vilebranch Soul Eater, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2649; -- Witherbark Scalper, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2650; -- Witherbark Zealot, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2651; -- Witherbark Hideskinner, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2652; -- Witherbark Venomblood, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2653; -- Witherbark Sadist, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2654; -- Witherbark Caller, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2721; -- Forsaken Bodyguard, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2972; -- Kodo Calf, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=65, DisplayIdProbability2=15, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=2975; -- Venture Co. Hireling, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=65, DisplayIdProbability2=10, DisplayIdProbability3=15, DisplayIdProbability4=10 WHERE Entry=2976; -- Venture Co. Laborer, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=70, DisplayIdProbability2=10, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=2977; -- Venture Co. Taskmaster, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=65, DisplayIdProbability2=10, DisplayIdProbability3=15, DisplayIdProbability4=10 WHERE Entry=2978; -- Venture Co. Worker, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=75, DisplayIdProbability2=8, DisplayIdProbability3=7, DisplayIdProbability4=10 WHERE Entry=2979; -- Venture Co. Supervisor, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2989; -- Bael'dun Digger, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=2990; -- Bael'dun Appraiser, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3082; -- [UNUSED] Narache Guard, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3128; -- Kul Tiras Sailor, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3129; -- Kul Tiras Marine, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=3131; -- Lightning Hide, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3195; -- Burning Blade Thug, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3196; -- Burning Blade Neophyte, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3197; -- Burning Blade Fanatic, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3198; -- Burning Blade Apprentice, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3199; -- Burning Blade Cultist, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3206; -- Voodoo Troll, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3207; -- Hexed Troll, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=70, DisplayIdProbability2=15, DisplayIdProbability3=15, DisplayIdProbability4=0 WHERE Entry=3282; -- Venture Co. Mercenary, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=65, DisplayIdProbability2=15, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=3283; -- Venture Co. Enforcer, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=8, DisplayIdProbability2=7, DisplayIdProbability3=75, DisplayIdProbability4=10 WHERE Entry=3284; -- Venture Co. Drudger, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=70, DisplayIdProbability2=10, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=3285; -- Venture Co. Peon, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=85, DisplayIdProbability2=7, DisplayIdProbability3=8, DisplayIdProbability4=0 WHERE Entry=3286; -- Venture Co. Overseer, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3297; -- Sen'jin Watcher, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=3300; -- Adder, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3374; -- Bael'dun Excavator, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3376; -- Bael'dun Soldier, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3377; -- Bael'dun Rifleman, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3378; -- Bael'dun Officer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3379; -- Burning Blade Bruiser, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3380; -- Burning Blade Acolyte, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=3382; -- Southsea Cannoneer, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3384; -- Southsea Privateer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3386; -- Theramore Preserver, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=3502; -- Ratchet Bruiser, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=20, DisplayIdProbability3=40, DisplayIdProbability4=0 WHERE Entry=3725; -- Dark Strand Cultist, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=60, DisplayIdProbability2=15, DisplayIdProbability3=10, DisplayIdProbability4=15 WHERE Entry=3727; -- Dark Strand Enforcer, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=12, DisplayIdProbability2=65, DisplayIdProbability3=13, DisplayIdProbability4=10 WHERE Entry=3728; -- Dark Strand Adept, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=35, DisplayIdProbability2=35, DisplayIdProbability3=15, DisplayIdProbability4=10 WHERE Entry=3730; -- Dark Strand Excavator, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3732; -- Forsaken Seeker, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3733; -- Forsaken Herbalist, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3734; -- Forsaken Thug, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3797; -- Cenarion Protector, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3804; -- Forsaken Intruder, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3806; -- Forsaken Infiltrator, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3807; -- Forsaken Assassin, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3808; -- Forsaken Dark Stalker, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3875; -- Haunted Servitor, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3876; -- Traumatized Spirit, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=5, DisplayIdProbability2=15, DisplayIdProbability3=65, DisplayIdProbability4=15 WHERE Entry=3879; -- Dark Strand Assassin, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=3893; -- Forsaken Scout, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=65, DisplayIdProbability2=15, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=3988; -- Venture Co. Operator, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=70, DisplayIdProbability2=20, DisplayIdProbability3=10, DisplayIdProbability4=0 WHERE Entry=3989; -- Venture Co. Logger, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=65, DisplayIdProbability2=15, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=3990; -- Venture Co. Cutter, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=65, DisplayIdProbability2=15, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=3991; -- Venture Co. Deforester, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=65, DisplayIdProbability2=10, DisplayIdProbability3=10, DisplayIdProbability4=15 WHERE Entry=3992; -- Venture Co. Engineer, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=75, DisplayIdProbability2=7, DisplayIdProbability3=8, DisplayIdProbability4=10 WHERE Entry=3993; -- Venture Co. Machine Smith, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=85, DisplayIdProbability2=8, DisplayIdProbability3=7, DisplayIdProbability4=0 WHERE Entry=3997; -- Venture Co. Overboss, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4051; -- Cenarion Botanist, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4052; -- Cenarion Druid, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=65, DisplayIdProbability2=15, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=4069; -- Venture Co. Planner, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=65, DisplayIdProbability2=15, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=4070; -- Venture Co. Builder, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=65, DisplayIdProbability2=15, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=4071; -- Venture Co. Grinder, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=2, DisplayIdProbability2=2, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=4075; -- Rat, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=2, DisplayIdProbability2=2, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=4166; -- Gazelle, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4280; -- Scarlet Preserver, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4281; -- Scarlet Scout, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4282; -- Scarlet Magician, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4283; -- Scarlet Sentry, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4284; -- Scarlet Augur, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4285; -- Scarlet Disciple, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4286; -- Scarlet Soldier, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4287; -- Scarlet Gallant, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4288; -- Scarlet Beastmaster, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4289; -- Scarlet Evoker, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4291; -- Scarlet Diviner, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4292; -- Scarlet Protector, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4293; -- Scarlet Scryer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4295; -- Scarlet Myrmidon, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4296; -- Scarlet Adept, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4297; -- Scarlet Conjuror, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4298; -- Scarlet Defender, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4299; -- Scarlet Chaplain, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4300; -- Scarlet Wizard, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4301; -- Scarlet Centurion, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4302; -- Scarlet Champion, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=0, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4306; -- Scarlet Torturer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4416; -- Defias Strip Miner, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4417; -- Defias Taskmaster, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4418; -- Defias Wizard, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=4429; -- Goblin Pit Crewman, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=4430; -- Gnome Pit Crewman, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4465; -- Vilebranch Warrior, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4466; -- Vilebranch Scalper, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4467; -- Vilebranch Soothsayer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4475; -- Blighted Zombie, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4493; -- Scarlet Avenger, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4505; -- Bloodsail Deckhand, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4540; -- Scarlet Monk, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=4624; -- Booty Bay Bruiser, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=5 WHERE Entry=4663; -- Burning Blade Augur, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=5 WHERE Entry=4664; -- Burning Blade Reaver, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=5 WHERE Entry=4665; -- Burning Blade Adept, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=5 WHERE Entry=4666; -- Burning Blade Felsworn, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=5 WHERE Entry=4667; -- Burning Blade Shadowmage, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=5 WHERE Entry=4668; -- Burning Blade Summoner, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=0, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4700; -- Aged Kodo, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=4701; -- Dying Kodo, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=0, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4702; -- Ancient Kodo, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=5 WHERE Entry=4705; -- Burning Blade Invoker, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4813; -- Twilight Shadowmage, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4947; -- Theramore Lieutenant, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4951; -- Theramore Practicing Guard, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4970; -- Defias Agent, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=4971; -- Slim's Friend, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=5184; -- Theramore Sentry, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=5185; -- Hammerhead Shark, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=5186; -- Basking Shark, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=5226; -- Murk Worm, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5243; -- Cursed Atal'ai, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5259; -- Atal'ai Witch Doctor, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5261; -- Enthralled Atal'ai, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5263; -- Mummified Atal'ai, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5267; -- Unliving Atal'ai, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5269; -- Atal'ai Priest, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5270; -- Atal'ai Corpse Eater, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5271; -- Atal'ai Deathwalker, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5273; -- Atal'ai High Priest, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=5434; -- Coral Shark, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=0, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5523; -- War Party Kodo, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5524; -- Caravan Watcher, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=0, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5525; -- Caravan Packhorse, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=0, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5554; -- [PH] PVP Wildlife, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5615; -- Wastewander Rogue, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5616; -- Wastewander Thief, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5617; -- Wastewander Shadow Mage, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5618; -- Wastewander Bandit, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5623; -- Wastewander Assassin, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5645; -- Sandfury Hideskinner, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5646; -- Sandfury Axe Thrower, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5647; -- Sandfury Firecaller, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5648; -- Sandfury Shadowcaster, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5649; -- Sandfury Blood Drinker, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5650; -- Sandfury Witch Doctor, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5839; -- Dark Iron Geologist, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5840; -- Dark Iron Steamsmith, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=5889; -- Mesa Earth Spirit, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=5890; -- Redrock Earth Spirit, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=0, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5896; -- Fire Spirit, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=5897; -- Corrupt Water Spirit, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=5997; -- Nethergarde Engineer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=6001; -- Nethergarde Analyst, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=60, DisplayIdProbability2=20, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=6004; -- Shadowsworn Cultist, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=6005; -- Shadowsworn Thug, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=6006; -- Shadowsworn Adept, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=35, DisplayIdProbability2=35, DisplayIdProbability3=20, DisplayIdProbability4=10 WHERE Entry=6007; -- Shadowsworn Enforcer, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=6008; -- Shadowsworn Warlock, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=6180; -- Defias Raider, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=6221; -- Addled Leper, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=6223; -- Leprous Defender, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=0, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=6224; -- Leprous Machinesmith, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=6271; -- Mouse, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=6391; -- Holdout Warrior, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=6392; -- Holdout Medic, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=6407; -- Holdout Technician, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=6575; -- Scarlet Trainee, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=6748; -- Water Spirit, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=6766; -- Ravenholdt Guard, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=6866; -- Defias Bodyguard, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=6927; -- Defias Dockworker, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7052; -- Defias Tower Patroller, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7056; -- Defias Tower Sentry, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7068; -- Condemned Acolyte, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7069; -- Condemned Monk, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7072; -- Cursed Justicar, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7075; -- Writhing Mage, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=7112; -- Jaedenar Cultist, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=7113; -- Jaedenar Guardian, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=7114; -- Jaedenar Enforcer, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=7115; -- Jaedenar Adept, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=7116; -- Jaedenar Dreadweaver, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=7117; -- Jaedenar Instigator, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=7118; -- Jaedenar Darkweaver, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=7119; -- Jaedenar Summoner, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=7120; -- Jaedenar Warlock, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7122; -- Shadow Council Champion, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7246; -- Sandfury Shadowhunter, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7247; -- Sandfury Soul Eater, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7270; -- Sandfury Zombie, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7276; -- Zul'Farrak Dead Hero, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7286; -- Zul'Farrak Zombie, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7307; -- Venture Co. Lookout, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7308; -- Venture Co. Patroller, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=3, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7360; -- Dun Garok Soldier, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=7401; -- Draenei Refugee, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7603; -- Leprous Assistant, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7725; -- Grimtotem Raider, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7726; -- Grimtotem Naturalist, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7727; -- Grimtotem Shaman, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7787; -- Sandfury Slave, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7788; -- Sandfury Drudge, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7805; -- Wastewander Scofflaw, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7809; -- Vilebranch Ambusher, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=30, DisplayIdProbability2=25, DisplayIdProbability3=25, DisplayIdProbability4=20 WHERE Entry=7855; -- Southsea Pirate, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=30, DisplayIdProbability2=25, DisplayIdProbability3=25, DisplayIdProbability4=20 WHERE Entry=7856; -- Southsea Freebooter, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=7857; -- Southsea Dock Worker, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=30, DisplayIdProbability2=30, DisplayIdProbability3=20, DisplayIdProbability4=20 WHERE Entry=7858; -- Southsea Swashbuckler, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7896; -- Southsea Buccaneer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7898; -- Pirate treasure trigger mob, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=30, DisplayIdProbability2=25, DisplayIdProbability3=25, DisplayIdProbability4=20 WHERE Entry=7899; -- Treasure Hunting Pirate, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=30, DisplayIdProbability2=30, DisplayIdProbability3=20, DisplayIdProbability4=20 WHERE Entry=7901; -- Treasure Hunting Swashbuckler, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7902; -- Treasure Hunting Buccaneer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7906; -- Goldshire Guard, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=0, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=7939; -- Feathermoon Sentinel, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=8017; -- Sen'jin Guardian, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=9, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=8055; -- Thelsamar Mountaineer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=8151; -- Nijel's Point Guard, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=8155; -- Kargath Grunt, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=8337; -- Dark Iron Steelshifter, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=8338; -- Dark Iron Marksman, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=8419; -- Twilight Idolater, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=8504; -- Dark Iron Sentry, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=8876; -- Sandfury Acolyte, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=8877; -- Sandfury Zealot, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=8880; -- Mechastrider, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=8886; -- Deviate Python, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=10, DisplayIdProbability2=25, DisplayIdProbability3=50, DisplayIdProbability4=15 WHERE Entry=8914; -- Twilight Bodyguard, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=8926; -- Deep Stinger, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=8927; -- Dark Screecher, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=25, DisplayIdProbability3=25, DisplayIdProbability4=0 WHERE Entry=9448; -- Scarlet Praetorian, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=9460; -- Gadgetzan Bruiser, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=9541; -- Blackbreath Crony, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=9547; -- Guzzling Patron, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=3, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=9557; -- [UNUSED] dun garok test, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=9696; -- Bloodaxe Worg, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=25, DisplayIdProbability3=25, DisplayIdProbability4=0 WHERE Entry=10117; -- Tortured Slave, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=10259; -- Worg Pup, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=10318; -- Blackhand Assassin, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=10381; -- Ravaged Cadaver, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=10382; -- Mangled Cadaver, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=10441; -- Plagued Rat, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=10461; -- Plagued Insect, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=20, DisplayIdProbability2=30, DisplayIdProbability3=30, DisplayIdProbability4=20 WHERE Entry=10469; -- Scholomance Adept, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=20, DisplayIdProbability2=30, DisplayIdProbability3=30, DisplayIdProbability4=20 WHERE Entry=10470; -- Scholomance Neophyte, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=20, DisplayIdProbability2=30, DisplayIdProbability3=30, DisplayIdProbability4=20 WHERE Entry=10471; -- Scholomance Acolyte, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=20, DisplayIdProbability2=30, DisplayIdProbability3=30, DisplayIdProbability4=20 WHERE Entry=10472; -- Scholomance Occultist, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=20, DisplayIdProbability2=30, DisplayIdProbability3=30, DisplayIdProbability4=20 WHERE Entry=10473; -- Scholomance Shadowcaster, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=20, DisplayIdProbability2=30, DisplayIdProbability3=30, DisplayIdProbability4=20 WHERE Entry=10475; -- Scholomance Student, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=20, DisplayIdProbability2=30, DisplayIdProbability3=30, DisplayIdProbability4=20 WHERE Entry=10476; -- Scholomance Necrolyte, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=20, DisplayIdProbability2=30, DisplayIdProbability3=30, DisplayIdProbability4=20 WHERE Entry=10477; -- Scholomance Necromancer, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=10479; -- Skulking Corpse, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=10480; -- Unstable Corpse, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=10481; -- Reanimated Corpse, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=10482; -- Risen Lackey, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=10483; -- Risen Flayer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=10484; -- Risen Terror, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=10485; -- Risen Aberration, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=10580; -- Fetid Zombie, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=10696; -- Refuge Pointe Defender, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=10951; -- Marauding Corpse, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=10988; -- Kodo Spirit, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=11030; -- Mindless Undead, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=11102; -- Argent Rider, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=11190; -- Everlook Bruiser, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=11196; -- Shatterspear Drummer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=11197; -- Mindless Skeleton, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=11198; -- Draenei Exile, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=20, DisplayIdProbability2=30, DisplayIdProbability3=30, DisplayIdProbability4=20 WHERE Entry=11257; -- Scholomance Handler, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=11281; -- Caer Darrow Horseman, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=11446; -- Gordok Spirit, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=11521; -- Kodo Apparition, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=20, DisplayIdProbability2=30, DisplayIdProbability3=30, DisplayIdProbability4=20 WHERE Entry=11582; -- Scholomance Dark Summoner, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=11628; -- Decaying Corpse, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=30, DisplayIdProbability2=30, DisplayIdProbability3=30, DisplayIdProbability4=15 WHERE Entry=11880; -- Twilight Avenger, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=30, DisplayIdProbability2=30, DisplayIdProbability3=25, DisplayIdProbability4=20 WHERE Entry=11882; -- Twilight Stonecaller, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=30, DisplayIdProbability2=30, DisplayIdProbability3=25, DisplayIdProbability4=20 WHERE Entry=11883; -- Twilight Master, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=12047; -- Stormpike Mountaineer, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=12050; -- Stormpike Defender, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=35, DisplayIdProbability2=35, DisplayIdProbability3=15, DisplayIdProbability4=15 WHERE Entry=12052; -- Frostwolf Warrior, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=12127; -- Stormpike Guardsman, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=12176; -- Tame Kodo, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=12319; -- Burning Blade Toxicologist, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=12320; -- Burning Blade Crusher, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=12352; -- Scarlet Trooper, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=12457; -- Blackwing Spellbinder, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=0, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=12470; -- [NOT USED] Death Talon Firetongue, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=0, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=12536; -- Illusion: Black Dragonkin, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=12856; -- Ashenvale Outrunner, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=12903; -- Splintertree Guard, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=9, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=12996; -- Mounted Ironforge Mountaineer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=9, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=12998; -- Dwarven Farmer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=5 WHERE Entry=13019; -- Burning Blade Seer, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=13022; -- Whip Lasher, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=9, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=13076; -- Dun Morogh Mountaineer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13087; -- Coldmine Invader, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13089; -- Coldmine Guard, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13097; -- Coldmine Surveyor, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13099; -- Irondeep Explorer, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=13116; -- Alliance Spirit Guide, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=13117; -- Horde Spirit Guide, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=13160; -- Carrion Swarmer, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=13317; -- Coldmine Miner, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=13323; -- Subterranean Diemetradon, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13324; -- Seasoned Guardsman, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13325; -- Seasoned Mountaineer, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13326; -- Seasoned Defender, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=35, DisplayIdProbability2=35, DisplayIdProbability3=15, DisplayIdProbability4=15 WHERE Entry=13330; -- Seasoned Warrior, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13331; -- Veteran Defender, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13333; -- Veteran Guardsman, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13335; -- Veteran Mountaineer, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=35, DisplayIdProbability2=35, DisplayIdProbability3=15, DisplayIdProbability4=15 WHERE Entry=13337; -- Veteran Warrior, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=13396; -- Irondeep Miner, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13422; -- Champion Defender, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13424; -- Champion Guardsman, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13426; -- Champion Mountaineer, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=35, DisplayIdProbability2=35, DisplayIdProbability3=15, DisplayIdProbability4=15 WHERE Entry=13428; -- Champion Warrior, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=13518; -- Veteran Outrunner, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=13519; -- Champion Outrunner, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13524; -- Stormpike Commando, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13525; -- Seasoned Commando, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13526; -- Veteran Commando, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13527; -- Champion Commando, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13528; -- Frostwolf Reaver, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13529; -- Seasoned Reaver, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13530; -- Veteran Reaver, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13531; -- Champion Reaver, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13534; -- Seasoned Coldmine Guard, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13535; -- Veteran Coldmine Guard, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13536; -- Champion Coldmine Guard, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13537; -- Seasoned Coldmine Surveyor, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13538; -- Veteran Coldmine Surveyor, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13539; -- Champion Coldmine Surveyor, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13540; -- Seasoned Irondeep Explorer, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13541; -- Veteran Irondeep Explorer, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13542; -- Champion Irondeep Explorer, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13549; -- Seasoned Coldmine Invader, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13550; -- Veteran Coldmine Invader, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=13551; -- Champion Coldmine Invader, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=14141; -- Stormpike Reclaimer, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=3, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=14275; -- Tamra Stormpike, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=30, DisplayIdProbability4=20 WHERE Entry=14284; -- Stormpike Battleguard, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=40, DisplayIdProbability3=10, DisplayIdProbability4=10 WHERE Entry=14285; -- Frostwolf Battleguard, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=14390; -- Expeditionary Mountaineer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=14393; -- Expeditionary Priest, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=0, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=14406; -- Roving Kodo, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=0, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=14486; -- Scourge Footsoldier, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=14499; -- Horde Orphan, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=14708; -- Decaying Warrior, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=14709; -- Blighted Dead, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=14748; -- Vilebranch Kidnapper, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=14869; -- Pygmy Cockatrice, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=14965; -- Frenzied Bloodseeker Bat, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=100, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=15080; -- Servant of the Hand, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=15088; -- Booty Bay Elite, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=15108; -- Forsaken Horse, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=15136; -- Hammerfall Elite, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=15201; -- Twilight Flamereaver, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=30, DisplayIdProbability2=30, DisplayIdProbability3=25, DisplayIdProbability4=20 WHERE Entry=15213; -- Twilight Overlord, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=20, DisplayIdProbability3=40, DisplayIdProbability4=0 WHERE Entry=15373; -- Halloween Pirate Captain, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=15376; -- Halloween Male Ghost, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=15377; -- Halloween Female Ghost, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=0, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=15545; -- Cenarion Outrider, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=33, DisplayIdProbability2=33, DisplayIdProbability3=33, DisplayIdProbability4=0 WHERE Entry=15591; -- Minion of Weavil, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=15616; -- Orgrimmar Legion Grunt, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=15618; -- Orgrimmar Legion Hexxer, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=15619; -- silithus test mob, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=30, DisplayIdProbability2=30, DisplayIdProbability3=20, DisplayIdProbability4=20 WHERE Entry=15685; -- Southsea Kidnapper, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=15724; -- Drunken Bruiser, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=15731; -- Darnassus Commendation Officer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=15733; -- Gnomeregan Commendation Officer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=15734; -- Ironforge Commendation Officer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=15735; -- Stormwind Commendation Officer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=15736; -- Orgrimmar Commendation Officer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=15737; -- Darkspear Commendation Officer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=15738; -- Undercity Commendation Officer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=15739; -- Thunder Bluff Commendation Officer, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=15760; -- Winter Reveler, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=0, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=15839; -- Might of Kalimdor Grunt, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=15852; -- Orgrimmar Elite Shieldguard, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=15856; -- Tauren Primalist, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=15857; -- Stormwind Cavalryman, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=15859; -- Stormwind Archmage, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=15863; -- Darkspear Shaman, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=0, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=15980; -- Naxxramas Cultist, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=0, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=15981; -- Naxxramas Acolyte, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=15983; -- [PH] Valentine Reveler, Female, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16030; -- Maggot, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16066; -- Spectral Assassin, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=0, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16067; -- Skeletal Steed, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=16068; -- Larva, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=50, DisplayIdProbability2=50, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16093; -- Spectral Stalker, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=16096; -- Steamwheedle Bruiser, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16124; -- Unrelenting Trainee, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=0, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16145; -- Deathknight Captain, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16229; -- Injured Argent Dawn Infantry, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16284; -- Argent Medic, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16368; -- Necropolis Acolyte, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=16371; -- Polymorphed Pig, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=2, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16372; -- Polymorphed Sheep, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=16377; -- Polymorphed Turtle, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=40, DisplayIdProbability2=20, DisplayIdProbability3=20, DisplayIdProbability4=20 WHERE Entry=16378; -- Argent Sentry, was 25 / 25 / 25 / 25
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16384; -- Argent Dawn Initiate, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16395; -- Argent Dawn Paladin, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16396; -- Stormwind Elite Guard, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16399; -- Bloodsail Traitor, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16433; -- Argent Dawn Crusader, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16434; -- Argent Dawn Champion, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16435; -- Argent Dawn Cleric, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16436; -- Argent Dawn Priest, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=0, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16505; -- Naxxramas Follower, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=0, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16506; -- Naxxramas Worshipper, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=1, DisplayIdProbability4=0 WHERE Entry=16511; -- Argent Mount, was 0 / 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16889; -- Stormwind Celebrant, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16892; -- Darnassus Celebrant, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16894; -- Thunder Bluff Celebrant, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16895; -- Undercity Celebrant, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=0, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=16995; -- Mouth of Kel'Thuzad, was 100 / 0
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=17038; -- Stormwind Firebreather, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=17049; -- Darnassus Firebreather, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=17050; -- Thunder Bluff Fireeater, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=17051; -- Undercity Fireeater, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=9, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=17765; -- Alliance Silithyst Sentinel, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=1, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=17766; -- Horde Silithyst Sentinel, was 0 / 100
UPDATE creature_template SET DisplayIdProbability1=1, DisplayIdProbability2=0, DisplayIdProbability3=0, DisplayIdProbability4=0 WHERE Entry=17869; -- Silithus Spice Sandworm Mortar Target, was 0 / 100
