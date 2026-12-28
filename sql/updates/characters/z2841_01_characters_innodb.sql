ALTER TABLE character_db_version CHANGE COLUMN required_z2838_01_characters_playerbot_saved_data_drop required_z2841_01_characters_innodb bit;

ALTER TABLE `character_db_version` ENGINE=InnoDB;
ALTER TABLE `bugreport` ENGINE=InnoDB;
ALTER TABLE `character_forgotten_skills` ENGINE=InnoDB;
ALTER TABLE `character_spell_cooldown` ENGINE=InnoDB;
ALTER TABLE `game_event_status` ENGINE=InnoDB;
