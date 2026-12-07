ALTER TABLE db_version CHANGE COLUMN required_z2839_01_mangos_creature_immunity_flags required_z2840_01_mangos_mask_widen bit;

ALTER TABLE spell_template MODIFY EffectItemType1 bigint unsigned NOT NULL DEFAULT '0';
ALTER TABLE spell_template MODIFY EffectItemType2 bigint unsigned NOT NULL DEFAULT '0';
ALTER TABLE spell_template MODIFY EffectItemType3 bigint unsigned NOT NULL DEFAULT '0';

