ALTER TABLE logs_db_version CHANGE COLUMN required_z2778_01_logs_anticheat required_z2841_01_logs_innodb bit;

ALTER TABLE `logs_db_version` ENGINE=InnoDB;
