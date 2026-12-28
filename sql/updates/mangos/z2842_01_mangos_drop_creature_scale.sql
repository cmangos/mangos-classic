ALTER TABLE db_version CHANGE COLUMN required_z2840_01_mangos_mask_widen required_z2842_01_mangos_drop_creature_scale bit;

ALTER TABLE creature_template DROP COLUMN `Scale`;
