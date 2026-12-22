#include "IndividualProgression.h"
#include <algorithm>
#include <cctype>
#include <set>

// IndividualProgression.VanillaProfessions (README): the base SQL files keep the profession data in ipp_prof_* tables.
// It is written to the core tables here, before they are loaded, only while the option is on. Per core table <t>:
//   ipp_prof_<t>          what the module wants in <t>
//   ipp_prof_<t>_remove   the AzerothCore rows the module deletes
//   ipp_prof_applied_<t>  what was written last
//   ipp_prof_backup_<t>   the core values it replaced
// Undoing goes by what was written, so a module update that changes or drops rows still gets the core values back.
namespace
{
    using Names = std::vector<std::string>;

    // The module owns whole rows.
    struct RowTable
    {
        std::string table;
        Names key;
        Names columns;           // every column of the core table
        Names removeColumns;     // the columns of ipp_prof_<t>_remove, empty when there is no such table
        std::string removeMatch; // r = removal row, c = core row. Trainer 651 and creatures 118754, 118771, 119187 and 121087 stay on the core tables
    };

    // The module owns some columns. NULL in ipp_prof_<t> = not set by the module.
    struct ColumnTable
    {
        std::string table;
        std::string key;
        Names columns;
    };

    std::vector<RowTable> const rowTables =
    {
        { "trainer", { "Id" }, { "Id", "Type", "Requirement", "Greeting", "VerifiedBuild" }, {}, "" },
        { "trainer_spell", { "TrainerId", "SpellId" },
            { "TrainerId", "SpellId", "MoneyCost", "ReqSkillLine", "ReqSkillRank", "ReqAbility1", "ReqAbility2", "ReqAbility3", "ReqLevel", "VerifiedBuild" },
            { "TrainerId", "SpellId" },
            "(r.`TrainerId` = 0 OR r.`TrainerId` = c.`TrainerId`) AND r.`SpellId` = c.`SpellId` AND c.`TrainerId` <> 651" },
        { "creature_default_trainer", { "CreatureId" }, { "CreatureId", "TrainerId" },
            { "CreatureId" },
            "r.`CreatureId` = c.`CreatureId` AND c.`CreatureId` NOT IN (118754, 118771, 119187, 121087)" },
        { "conditions",
            { "SourceTypeOrReferenceId", "SourceGroup", "SourceEntry", "SourceId", "ElseGroup", "ConditionTypeOrReference", "ConditionTarget", "ConditionValue1", "ConditionValue2", "ConditionValue3" },
            { "SourceTypeOrReferenceId", "SourceGroup", "SourceEntry", "SourceId", "ElseGroup", "ConditionTypeOrReference", "ConditionTarget", "ConditionValue1", "ConditionValue2", "ConditionValue3",
                "NegativeCondition", "ErrorType", "ErrorTextId", "ScriptName", "Comment" },
            { "SourceGroup" },
            "r.`SourceGroup` = c.`SourceGroup` AND c.`SourceTypeOrReferenceId` = 15 AND c.`SourceEntry` = 0 AND c.`ConditionTypeOrReference` = 7" },
        { "npc_vendor", { "entry", "item", "ExtendedCost" }, { "entry", "slot", "item", "maxcount", "incrtime", "ExtendedCost", "VerifiedBuild" },
            { "entry", "item" },
            "(r.`entry` = 0 OR r.`entry` = c.`entry`) AND r.`item` = c.`item` AND c.`entry` NOT IN (118754, 118771, 119187, 121087)" },
        { "item_template_locale", { "ID", "locale" }, { "ID", "locale", "Name", "Description", "VerifiedBuild" },
            { "ID", "locale" },
            "r.`ID` = c.`ID` AND (r.`locale` = '' OR r.`locale` = c.`locale`)" },
    };

    std::vector<ColumnTable> const columnTables =
    {
        { "creature_template", "entry", { "subname", "npcflag", "type_flags" } },
        { "quest_template", "ID", { "RewardItem1", "RewardItem2", "RewardItem3", "RewardItem4", "RewardAmount1", "RewardAmount2", "RewardAmount3", "RewardAmount4" } },
        { "item_template", "entry", { "description", "spellid_1", "spellcharges_1", "spellppmRate_1", "RequiredLevel", "SellPrice" } },
    };

    struct ProfessionStatements
    {
        Names apply;
        Names restore;
        std::vector<std::pair<std::string, std::string>> columns; // every (table, column) the statements name

        void AddColumns(Names const& tables, Names const& names)
        {
            for (std::string const& table : tables)
                for (std::string const& name : names)
                    columns.emplace_back(table, name);
        }
    };

    // "`a`, `b`", or "c.`a`, c.`b`" with a prefix
    std::string NameList(Names const& columns, std::string const& prefix = "")
    {
        std::string text;
        for (std::string const& column : columns)
            text += (text.empty() ? "" : ", ") + prefix + "`" + column + "`";
        return text;
    }

    // "x.`a` = y.`a` AND x.`b` = y.`b`"
    std::string EqualList(Names const& columns, std::string const& x, std::string const& op, std::string const& y)
    {
        std::string text;
        for (std::string const& column : columns)
            text += (text.empty() ? "" : " AND ") + x + ".`" + column + "` " + op + " " + y + ".`" + column + "`";
        return text;
    }

    ProfessionStatements BuildProfessionStatements()
    {
        ProfessionStatements result;
        Names& apply = result.apply;
        Names& restore = result.restore;

        for (RowTable const& table : rowTables)
        {
            std::string const& t = table.table;
            std::string const columns = NameList(table.columns);

            // Core rows still equal to what was written go, and what they replaced comes back.
            restore.push_back("DELETE c FROM `" + t + "` c JOIN `ipp_prof_applied_" + t + "` a ON " + EqualList(table.key, "a", "=", "c") + " WHERE " + EqualList(table.columns, "a", "<=>", "c"));
            restore.push_back("INSERT IGNORE INTO `" + t + "` (" + columns + ") SELECT " + columns + " FROM `ipp_prof_backup_" + t + "`");
            restore.push_back("DELETE FROM `ipp_prof_applied_" + t + "`");
            restore.push_back("DELETE FROM `ipp_prof_backup_" + t + "`");

            // Back up the core rows the module replaces or removes, delete them, and write the module's rows.
            std::string condition = "EXISTS (SELECT 1 FROM `ipp_prof_" + t + "` m WHERE " + EqualList(table.key, "m", "=", "c") + ")";
            if (!table.removeColumns.empty())
                condition += " OR EXISTS (SELECT 1 FROM `ipp_prof_" + t + "_remove` r WHERE " + table.removeMatch + ")";
            apply.push_back("INSERT INTO `ipp_prof_backup_" + t + "` (" + columns + ") SELECT " + NameList(table.columns, "c.") + " FROM `" + t + "` c WHERE " + condition);
            apply.push_back("DELETE c FROM `" + t + "` c WHERE " + condition);
            apply.push_back("INSERT INTO `" + t + "` (" + columns + ") SELECT " + columns + " FROM `ipp_prof_" + t + "`");
            apply.push_back("INSERT INTO `ipp_prof_applied_" + t + "` (" + columns + ") SELECT " + columns + " FROM `ipp_prof_" + t + "`");

            result.AddColumns({ t, "ipp_prof_" + t, "ipp_prof_applied_" + t, "ipp_prof_backup_" + t }, table.columns);
            if (!table.removeColumns.empty())
                result.AddColumns({ "ipp_prof_" + t + "_remove" }, table.removeColumns);
        }

        for (ColumnTable const& table : columnTables)
        {
            std::string const& t = table.table;
            std::string const key = "`" + table.key + "`";
            std::string const keyAndColumns = key + ", " + NameList(table.columns);

            // A column goes back where it still holds what was written.
            for (std::string const& column : table.columns)
                restore.push_back("UPDATE `" + t + "` c JOIN `ipp_prof_applied_" + t + "` a ON a." + key + " = c." + key + " JOIN `ipp_prof_backup_" + t + "` b ON b." + key + " = c." + key +
                    " SET c.`" + column + "` = b.`" + column + "` WHERE a.`" + column + "` IS NOT NULL AND c.`" + column + "` <=> a.`" + column + "`");
            restore.push_back("DELETE FROM `ipp_prof_applied_" + t + "`");
            restore.push_back("DELETE FROM `ipp_prof_backup_" + t + "`");

            // Back up the columns the module sets (NULL for the others), then set them.
            std::string backup = "c." + key;
            for (std::string const& column : table.columns)
                backup += ", IF(m.`" + column + "` IS NULL, NULL, c.`" + column + "`)";
            apply.push_back("INSERT INTO `ipp_prof_backup_" + t + "` (" + keyAndColumns + ") SELECT " + backup + " FROM `" + t + "` c JOIN `ipp_prof_" + t + "` m ON m." + key + " = c." + key);
            for (std::string const& column : table.columns)
                apply.push_back("UPDATE `" + t + "` c JOIN `ipp_prof_" + t + "` m ON m." + key + " = c." + key + " SET c.`" + column + "` = m.`" + column + "` WHERE m.`" + column + "` IS NOT NULL");
            apply.push_back("INSERT INTO `ipp_prof_applied_" + t + "` (" + keyAndColumns + ") SELECT " + keyAndColumns + " FROM `ipp_prof_" + t + "`");

            Names all = table.columns;
            all.push_back(table.key);
            result.AddColumns({ t, "ipp_prof_" + t, "ipp_prof_applied_" + t, "ipp_prof_backup_" + t }, all);
        }

        result.AddColumns({ "ipp_prof_state" }, { "feature", "applied", "commit_token" });
        return result;
    }

    std::string ToLower(std::string text)
    {
        std::transform(text.begin(), text.end(), text.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return text;
    }

    // AzerothCore stops the worldserver on an unknown table or column (MySQL errno 1054 and 1146), so the statements only run when everything they name exists.
    std::string MissingColumns(std::vector<std::pair<std::string, std::string>> const& columns)
    {
        std::set<std::pair<std::string, std::string>> found;
        if (QueryResult result = WorldDatabase.Query("SELECT TABLE_NAME, COLUMN_NAME FROM information_schema.COLUMNS WHERE TABLE_SCHEMA = DATABASE()"))
        {
            do
            {
                found.emplace((*result)[0].Get<std::string>(), ToLower((*result)[1].Get<std::string>()));
            } while (result->NextRow());
        }

        std::string missing;
        for (auto const& [table, column] : columns)
            if (!found.count({ table, ToLower(column) }))
                missing += (missing.empty() ? "" : ", ") + table + "." + column;
        return missing;
    }
}

void IndividualProgression::ApplyProfessionData() const
{
    ProfessionStatements const statements = BuildProfessionStatements();

    std::string const missing = MissingColumns(statements.columns);
    if (!missing.empty())
    {
        LOG_ERROR("module", "IndividualProgression: profession data left as it is, missing in the world database: {} (are the module's world SQL files applied?)", missing);
        return;
    }

    QueryResult state = WorldDatabase.Query("SELECT IFNULL(MAX(`applied`), 0), IFNULL(MAX(`commit_token`), 0) FROM `ipp_prof_state` WHERE `feature` = 'professions'");
    if (!state)
    {
        LOG_ERROR("module", "IndividualProgression: reading ipp_prof_state failed, profession data left as it is");
        return;
    }

    bool const applied = (*state)[0].Get<uint8>() != 0;
    uint32 const commitToken = (*state)[1].Get<uint32>() + 1;
    if (!VanillaProfessions && !applied)
        return;

    // Every apply starts from AzerothCore's values, so the result does not depend on which SQL files changed since the last start.
    auto trans = WorldDatabase.BeginTransaction();
    for (std::string const& sql : statements.restore)
        trans->Append(sql);
    if (VanillaProfessions)
        for (std::string const& sql : statements.apply)
            trans->Append(sql);
    trans->Append("REPLACE INTO `ipp_prof_state` (`feature`, `applied`, `commit_token`) VALUES ('professions', {}, {})", VanillaProfessions ? 1 : 0, commitToken);
    WorldDatabase.DirectCommitTransaction(trans);

    // DirectCommitTransaction only logs a failure. The token shows whether this transaction was committed.
    QueryResult result = WorldDatabase.Query("SELECT `commit_token` FROM `ipp_prof_state` WHERE `feature` = 'professions'");
    if (!result || (*result)[0].Get<uint32>() != commitToken)
    {
        LOG_ERROR("module", "IndividualProgression: writing the profession data failed, see the SQL errors above");
        return;
    }

    LOG_INFO("module", "IndividualProgression: profession data {}", VanillaProfessions ? "applied" : "removed, the values it replaced are restored");
}
