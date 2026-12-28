ALTER TABLE realmd_db_version CHANGE COLUMN required_z2820_01_realmd_joindate_datetime required_z2841_01_realmd_innodb bit;

ALTER TABLE `realmd_db_version` ENGINE=InnoDB;
ALTER TABLE `account` ENGINE=InnoDB;
ALTER TABLE `account_banned` ENGINE=InnoDB;
ALTER TABLE `ip_banned` ENGINE=InnoDB;
ALTER TABLE `realmcharacters` ENGINE=InnoDB;
ALTER TABLE `realmlist` ENGINE=InnoDB;
ALTER TABLE `uptime` ENGINE=InnoDB;
