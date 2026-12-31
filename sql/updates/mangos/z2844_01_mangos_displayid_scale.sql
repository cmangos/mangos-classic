ALTER TABLE db_version CHANGE COLUMN required_z2843_01_mangos_creature_model_data required_z2844_01_mangos_displayid_scale bit;

ALTER TABLE creature_template
    ADD COLUMN `DisplayIdScale1` float NOT NULL DEFAULT '1' AFTER `DisplayId4`,
    ADD COLUMN `DisplayIdScale2` float NOT NULL DEFAULT '1' AFTER `DisplayIdScale1`,
    ADD COLUMN `DisplayIdScale3` float NOT NULL DEFAULT '1' AFTER `DisplayIdScale2`,
    ADD COLUMN `DisplayIdScale4` float NOT NULL DEFAULT '1' AFTER `DisplayIdScale3`;
