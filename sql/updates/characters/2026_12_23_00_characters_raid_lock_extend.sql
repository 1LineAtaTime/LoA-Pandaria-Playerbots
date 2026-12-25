-- Raid lock extension (Raid Information window, "Extend Raid Lock"): a permanent lock with `extended` = 1 survives
-- the next global reset, which sets it back to 0.
-- Apply before starting the new worldserver: its prepared statements use the column. The old one ignores it.
-- Re-runnable: the ADD COLUMN is guarded by information_schema.
SET @has := (SELECT COUNT(*) FROM information_schema.COLUMNS WHERE TABLE_SCHEMA = DATABASE()
    AND TABLE_NAME = 'character_instance' AND COLUMN_NAME = 'extended');
SET @ddl := IF(@has = 0, 'ALTER TABLE `character_instance` ADD COLUMN `extended` tinyint unsigned NOT NULL DEFAULT 0 COMMENT ''lock survives the next global reset'' AFTER `permanent`', 'DO 0');
PREPARE stmt FROM @ddl;
EXECUTE stmt;
DEALLOCATE PREPARE stmt;
