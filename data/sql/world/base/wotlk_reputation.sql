-- patch 3.3 increased reputation gained for several wotlk factions by 30%
-- because of progression, players will work on these faction reputations during patch 3.0 before this 30% boost was in the game
DELETE FROM `reputation_reward_rate` WHERE `faction` IN
(1090,  -- Kirin Tor
 1091,  -- The Wyrmrest Accord
 1098,  -- Knights of the Ebon Blade
 1106,  -- Argent Crusade
 1119); -- The Sons of Hodir

-- The Sons of Hodir
-- with the 30% boost removed players will now start at 2000/3000 neutral
-- several of these quests already had the right reputation requirement, I just included them all to have a clear overview
UPDATE `quest_template_addon` SET `RequiredMinRepFaction` = 1119 WHERE `ID` IN
(12981, 12966, 12967, 12977, 12975, 12976, 13006, 12985, 12987, 12994, 13003, 13001, 13559);

UPDATE `quest_template_addon` SET `RequiredMinRepValue` = 0    WHERE `ID` IN (12966, 12967, 12981, 13559);
UPDATE `quest_template_addon` SET `RequiredMinRepValue` = 3000 WHERE `ID` IN (12975, 12976, 12977, 12985, 12987, 13006, 13011);
UPDATE `quest_template_addon` SET `RequiredMinRepValue` = 9000 WHERE `ID` IN (12994, 13001, 13003);
