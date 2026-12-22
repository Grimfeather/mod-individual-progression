# Individual Player Progression

## Azerothcore Playerbots Module

This module simulates progress through expansions and expansion tiers for individual players.

Each tier is designed to simulate the experience of being within that tier and expansion, within the limitations of the WotLK client. This means Vanilla content is like it was during Vanilla WoW.

The goal of the module is to focus on the journey of the player. All catch-up mechanics have been removed. There is no goal to rush to end-game or find a "fresh" server, because each new character is a fresh experience.

Note that this module either requires many players working together, or adjustments for smaller raid size to allow individual groups to progress. This module works well together with Playerbots and NPCbots.

Lower-level content added in later expansions that is not "catch-up" content has NOT been removed. This includes Draenei and Blood Elf starting zones, Inscription and Jewelcrafting skills, new quests and hubs added to the Vanilla world in TBC, and so on. I feel this content does not negatively impact the player journey like "catch-up" content. Some of this content can optionally be phased until the appropriate patch in which it was introduced for those who prefer an even more authentic Vanilla world - see the optional SQL files for more details.

## Some Included Features
* NPCs and Game Objects are aware of individual player progress, visible depending on player progression
* Restoration of content that was removed, nerfed or released in a later patch. (examples: original Naxxramas, Onyxia, TBC Attunement quests and open world elites)
* Overhaul of vanilla creatures and quests. (Smart AI, quest drop chances, creature respawn times, patrols and spawn locations have all been restored.)
* Optional power and healing adjustment for Vanilla and TBC content to simulate the original world difficulty.
* WotLK emblems progression.
* Original vanilla AV
* Isle of Quel'Danas Progression
* Playerbots support

Here you can find a list of all the [changes](https://github.com/ZhengPeiRu21/mod-individual-progression/wiki/List-of-Changes) and [progression tiers](https://github.com/ZhengPeiRu21/mod-individual-progression/wiki/List-of-Progression-Tiers).

Options are provided that allow changes to the player experience, based on preference. Please see the config file.

## How to Install
Please see [How to Install](https://github.com/ZhengPeiRu21/mod-individual-progression/wiki/How-to-Install)

- A few edits to the core are required
- Read: required/instructions.txt

## Please Note!
For item changes to take effect, please ensure *DBC.EnforceItemAttributes is set to 0*! This will allow the module to override item stats with their correct Vanilla/TBC values.

### Optional Data Files
Some changes for Vanilla and TBC content require DBC modification. The .mpq file for the client and .dbc files for the server can be found in the "optional" directory. These changes include requiring Vanilla reagents such as Flint and Steel for campfires, changing Level 60 enchanting to use Vanilla and not TBC reagents, profession leveling adjustments, etc. These files are all optional and the module will work without the patch, but these recipes will remain their WotLK versions.

### Optional Recommended Addons
- MultiBot: https://github.com/Wishmaster117/MultiBot-Chatless
- Character Services: https://github.com/Badgermilk0/mod-character-services
- Reagent Bank Account: https://github.com/Grimfeather/mod-reagent-bank-account

## VanillaProfessions
`IndividualProgression.VanillaProfessions` (default 1) turns the module's profession data on and off. With 1 the profession trainers, what they teach, the Cooking/First Aid/Fishing ranks and the rank books are the module's. With 0 they are AzerothCore's 3.3.5a data in every tier. `ProfessionTierCap` is a separate option and still limits the rank per tier. A change needs a restart.

The base SQL files write the profession data to `ipp_prof_*` tables. At startup, before the core tables are loaded, the worldserver copies that data to the core tables with the option at 1, or puts AzerothCore's values back with the option at 0. Per core table `<t>`:

| Table | Holds |
|---|---|
| `ipp_prof_<t>` | what the module wants in `<t>`. NULL in a `creature_template`, `quest_template` or `item_template` column means "not set by the module" |
| `ipp_prof_<t>_remove` | the AzerothCore rows the module deletes. 0 or '' means every trainer, vendor or locale |
| `ipp_prof_applied_<t>`, `ipp_prof_backup_<t>` | what the worldserver wrote last, and what it replaced |

### Databases from before this option
The module's older SQL wrote its profession data straight to the core tables, so there is no copy of AzerothCore's values and the option at 0 keeps the module's professions. The safe way to change that is to create the world database again. To repair the existing one:
1. Set the option to 0 and start the worldserver once.
2. Stop it. In `trainer`, `trainer_spell`, `creature_default_trainer`, `conditions`, `npc_vendor` and `item_template_locale`, delete the rows with the keys in `ipp_prof_<t>` and `ipp_prof_<t>_remove`, and then insert AzerothCore's rows for those keys. Many of the module's rows have no AzerothCore row, so they have to be deleted first. Leave out trainer 651 and creatures 118754, 118771, 119187 and 121087.
3. In `creature_template`, `quest_template` and `item_template`, set the columns that `ipp_prof_<t>` has back to AzerothCore's values.

Don't import whole AzerothCore table files. They also remove the module's other changes.

Keep that order. A start with the option at 1 stores the old rows as backup, and the next start with 0 puts them back.

### Changing profession data
* Write trainers, trainer spells, profession vendors and rank books, and a profession NPC's `subname`, `npcflag` and `type_flags` to `ipp_prof_<t>`, not to the core table. If the module owns the row, the next start overwrites what is in the core table. If it does not, the option does not cover the change.
* A DELETE of AzerothCore's rows also needs those rows in `ipp_prof_<t>_remove`.
* Before an UPDATE of `ipp_prof_creature_template`, `ipp_prof_quest_template` or `ipp_prof_item_template`, add the key with `INSERT IGNORE`.
* Trainer 651 and creatures 118754, 118771, 119187 and 121087 (TBC Leatherworking) stay on the core tables.

### Known limits
* The option covers what AzerothCore's profession trainers teach. With the option at 0, recipes that no trainer teaches and the tier conditions on what vendors sell, such as Jewelcrafting tools, stay the module's.
* The four Outland Leatherworking trainers (18754, 18771, 19187, 21087) stay hidden until a player has passed TBC tier 2 (`PROGRESSION_TBC_TIER_2`), also with the option at 0. Until then the player sees the module's copies of them.
* If something else changes a row that the module wrote to a core table, such as a manual edit or an AzerothCore update, the option at 0 keeps that changed row and AzerothCore's old value is lost. A row that an AzerothCore update deletes comes back.
* The profession trainers of patch 3.1 in Shattrath (33608-33684, 35099, 35101) stay removed with the option at 0.

## Discord
[https://discord.gg/PTXxh3KSgQ](https://discord.gg/PTXxh3KSgQ)

## Thank You
Special thanks to the following contributors and projects that made this module possible:
* AzerothCore and TrinityCore, along with ancestors Mangos.
* AzerothCore mod-war-effort
* AzerothCore mod-pvp-titles
* vMangos for Vanilla game and patch progression data
* cMangos for TBC game data
* Sogladev for Naxx 40 scripts and data
* ZhengPeiRu21 for creating the original version of this module.
