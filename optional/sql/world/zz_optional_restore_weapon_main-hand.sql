/*
    Some weapons in Vanilla and TBC used to be main-hand only instead of just one-hand. 
    This optional file restores the inventory type to main-hand for these weapons. 
    There are some optional changes found at the bottom of this file, 
    because some weapons (mostly TBC) were changed late in the expansion.
*/

-- Vanilla weapons, main hand only as in patch 1.12.1

-- Axes
UPDATE `item_template` SET `InventoryType` = 21 WHERE `entry` IN
(811,    -- Axe of the Deep Woods
 826,    -- Brutish Riverpaw Axe
 885,    -- Black Metal Axe
 1459,   -- Shadowhide Scalper
 1927,   -- Deadmines Cleaver
 2044,   -- Crescent of Forlorn Spirits
 2265,   -- Stonesplinter Axe
 2807,   -- Guillotine Axe
 2815,   -- Curve-bladed Ripper
 2878,   -- Bearded Boneaxe
 3154,   -- Thelsamar Axe
 3489,   -- Thick War Axe
 3755,   -- Fish Gutter
 4126,   -- Guerrilla Cleaver
 4445,   -- Flesh Carver
 4824,   -- Blurred Axe
 4826,   -- Marauder Axe
 4949,   -- Orcish Cleaver
 5344,   -- Pointed Axe
 5459,   -- Defender Axe
 6194,   -- Barreling Reaper
 6738,   -- Bleeding Crescent
 6966,   -- Elunite Axe
 6978,   -- Umbral Axe
 6979,   -- Haggard's Axe
 7115,   -- Heirloom Axe
 7326,   -- Thun'grim's Axe
 7761,   -- Steelclaw Reaver
 7941,   -- Heavy Mithril Axe
 9478,   -- Ripsaw
 9684,   -- Force of the Hippogryph
 10623,  -- Winter's Bite
 10744,  -- Axe of the Ebon Drake
 10805,  -- Eater of the Dead
 11702,  -- Grizzle's Skinner
 10837,  -- Tooth of Eranikus
 11920,  -- Wraith Scythe
 12527,  -- Ribsplitter
 12621,  -- Demonfork
 12773,  -- Ornate Thorium Handaxe
 12798,  -- Annihilator
 13408,  -- Soul Breaker
 13952,  -- Iceblade Hacker
 17016,  -- Dark Iron Destroyer
 17704,  -- Edge of Winter
 20723); -- Brann's Trusty Pick

-- Maces
UPDATE `item_template` SET `InventoryType` = 21 WHERE `entry` IN
(810,    -- Hammer of the Northern Wind
 827,    -- Wicked Blackjack
 868,    -- Ardent Custodian
 920,    -- Wicked Spiked Mace
 1214,   -- Gnoll Punisher
 1296,   -- Blackrock Mace
 1394,   -- Driftwood Club
 1440,   -- Gnoll Skull Basher
 1457,   -- Shadowhide Mace
 1480,   -- Fist of the People's Militia
 1721,   -- Viking Warhammer
 1926,   -- Weighted Sap
 1938,   -- Block Mallet
 1958,   -- Petrified Shinbone
 2256,   -- Skeletal Club
 2267,   -- Stonesplinter Mace
 2821,   -- Mo'grosh Masher
 3223,   -- Frostmane Scepter
 3414,   -- Crested Scepter
 3491,   -- Heavy Bronze Mace
 3492,   -- Mighty Iron Hammer
 3570,   -- Bonegrinding Pestle
 4122,   -- Bookmaker's Scepter
 4303,   -- Cranial Thumper
 4439,   -- Bruiser Club
 4511,   -- Black Water Hammer
 4948,   -- Stinging Mace
 4971,   -- Skorn's Hammer
 4978,   -- Ryedol's Hammer
 5324,   -- Engineer's Hammer
 5587,   -- Thornroot Club
 5757,   -- Hardwood Cudgel
 6196,   -- Noboru's Cudgel
 6323,   -- Baron's Scepter
 6804,   -- Windstorm Hammer
 6968,   -- Elunite Hammer
 6982,   -- Umbral Mace
 6983,   -- Haggard's Hammer
 7117,   -- Heirloom Hammer
 7328,   -- Thun'grim's Mace
 7752,   -- Dreamslayer
 7945,   -- Big Black Mace
 7946,   -- Runed Mithril Hammer
 7954,   -- The Shatterer
 8708,   -- Hammer of Expertise
 9639,   -- The Hand of Antu'sul
 9651,   -- Gryphon Rider's Stormhammer
 9686,   -- Spirit of the Faerie Dragon
 10838,  -- Might of Hakkar
 11120,  -- Belgrom's Hammer
 11684,  -- Ironfoe
 11805,  -- Rubidium Hammer
 11906,  -- Beastsmasher
 11964,  -- Swiftstrike Cudgel
 12781,  -- Serenity
 12792,  -- Volcanic Hammer
 12794,  -- Masterwork Stormhammer
 13006,  -- Mass of McGowan
 13024,  -- Beazel's Basher
 13025,  -- Deadwood Sledge
 13026,  -- Heaven's Light
 13027,  -- Bonesnapper
 13028,  -- Bludstone Hammer
 13048,  -- Looming Gavel
 13349,  -- Scepter of the Unholy
 15445,  -- Hammer of Orgrimmar
 15863,  -- Grave Scepter
 16769,  -- Furbolg Medicine Totem
 17003,  -- Skullstone Hammer
 17039,  -- Skullbreaker
 17112,  -- Empyrean Demolisher
 17943,  -- Fist of Stone
 18044,  -- Hurley's Tankard
 18671,  -- Baron Charr's Sceptre
 19335,  -- Spineshatter
 20580,  -- Hammer of Bestial Fury
 20648,  -- Cold Forged Hammer
 21407,  -- Mace of Unending Life
 22384); -- Persuader

-- Swords
UPDATE `item_template` SET `InventoryType` = 21 WHERE `entry` IN
(809,    -- Bloodrazor
 869,    -- Dazzling Longsword
 886,    -- Black Metal Shortsword
 1219,   -- Redridge Machete
 1469,   -- Scimitar of Atun
 1482,   -- Shadowfang
 1493,   -- Heavy Marauder Scimitar
 1727,   -- Sword of Decay
 1728,   -- Teebu's Blazing Longsword
 1925,   -- Defias Rapier
 2011,   -- Twisted Sabre
 2018,   -- Skeletal Longsword
 2035,   -- Sword of the Night Sky
 2046,   -- Bluegill Kukri
 2244,   -- Krol Blade
 2263,   -- Phytoblade
 3400,   -- Lucine Longsword
 3462,   -- Talonstrike
 3849,   -- Hardened Iron Shortsword
 3935,   -- Smott's Cutlass
 4116,   -- Olmann Sewar
 4765,   -- Enamelled Broadsword
 4766,   -- Feral Blade
 4977,   -- Sword of Hammerfall
 5744,   -- Pale Skinner
 6504,   -- Wingblade
 6622,   -- Sword of Zeal
 6967,   -- Elunite Sword
 6984,   -- Umbral Sword
 6985,   -- Haggard's Sword
 7118,   -- Heirloom Sword
 7329,   -- Thun'grim's Sword
 7943,   -- Wicked Mithril Blade
 7961,   -- Phantom Blade
 8224,   -- Silithid Ripper
 8226,   -- The Butcher
 9446,   -- Electrocutioner Leg
 10696,  -- Enchanted Azsharite Felbane Sword
 10803,  -- Blade of the Wretched
 11121,  -- Darkwater Talwar
 11817,  -- Lord General's Sword
 12797,  -- Frostguard
 12974,  -- The Black Knight
 13953,  -- Silent Fang
 14145,  -- Cursed Felblade
 14576,  -- Ebon Hilt of Marduk
 17015,  -- Dark Iron Reaver
 18348,  -- Quel'Serrar
 19867,  -- Bloodlord's Defender
 19968,  -- Fiery Retributer
 21395,  -- Blade of Eternal Justice
 22332); -- Blade of Necromancy

-- Daggers
UPDATE `item_template` SET `InventoryType` = 21 WHERE `entry` IN
(12709,  -- Finkle's Skinner
 12791,  -- Barman Shanker
 17710,  -- Charstone Dirk
 18372,  -- Blade of the New Moon
 18491); -- Lorespinner

/* Vanilla weapons, used to be main hand only, but not in patch 1.12.1 */
-- UPDATE `item_template` SET `InventoryType` = 21 WHERE `entry` = 18683; -- Hammer of the Vesper
-- UPDATE `item_template` SET `InventoryType` = 21 WHERE `entry` = 19019; -- Thunderfury, Blessed Blade of the Windseeker

/* TBC weapons, used to be main hand only, but not in patch 2.4.3 */
-- UPDATE `item_template` SET `InventoryType` = 21 WHERE `entry` = 24020; -- Shadowrend Longblade
-- UPDATE `item_template` SET `InventoryType` = 21 WHERE `entry` = 24356; -- Wastewalker Shiv
-- UPDATE `item_template` SET `InventoryType` = 21 WHERE `entry` = 25964; -- Shaarde the Lesser
-- UPDATE `item_template` SET `InventoryType` = 21 WHERE `entry` = 28431; -- The Planer Edge
-- UPDATE `item_template` SET `InventoryType` = 21 WHERE `entry` = 28432; -- Black Planar Edge
-- UPDATE `item_template` SET `InventoryType` = 21 WHERE `entry` = 28433; -- Wicked Edge of the Planes
-- UPDATE `item_template` SET `InventoryType` = 21 WHERE `entry` = 28437; -- Drakefist Hammer
-- UPDATE `item_template` SET `InventoryType` = 21 WHERE `entry` = 28438; -- Dragonmaw
-- UPDATE `item_template` SET `InventoryType` = 21 WHERE `entry` = 28439; -- Dragonstrike
-- UPDATE `item_template` SET `InventoryType` = 21 WHERE `entry` = 28657; -- Fool's Bane
-- UPDATE `item_template` SET `InventoryType` = 21 WHERE `entry` = 28767; -- The Decapitator
-- UPDATE `item_template` SET `InventoryType` = 21 WHERE `entry` = 29456; -- Gift of the Ethereal
-- UPDATE `item_template` SET `InventoryType` = 21 WHERE `entry` = 30058; -- Mallet of the Tides
-- UPDATE `item_template` SET `InventoryType` = 21 WHERE `entry` = 30072; -- Light Skyforged Axe
-- UPDATE `item_template` SET `InventoryType` = 21 WHERE `entry` = 30073; -- Light Emberforged Hammer
-- UPDATE `item_template` SET `InventoryType` = 21 WHERE `entry` = 30087; -- Stormforged Axe
-- UPDATE `item_template` SET `InventoryType` = 21 WHERE `entry` = 30089; -- Lavaforged Warhammer
