// Copyright (c) rAthena Dev Teams - Licensed under GNU GPL
// For more information, see LICENCE in the main folder

#include "vanishingslash.hpp"

#include <config/core.hpp>

#include "map/status.hpp"

SkillVanishingSlash::SkillVanishingSlash() : WeaponSkillImpl(NJ_KASUMIKIRI) {
}

void SkillVanishingSlash::applyAdditionalEffects(block_list* src, block_list* target, uint16 skill_lv, t_tick tick, int32 attack_type, enum damage_lv dmg_lv) const {
	// 1. Animação visual de lentidão na cabeça do alvo
	clif_specialeffect(target, EF_DECAGILITY, AREA);

	// 2. Slow (Quagmire Nv 5 = -50% de movimento e AGI/DEX por 3 segundos)
	// Usa SCSTART_NOAVOID para garantir o acerto em monstros e players
	sc_start4(src, target, SC_QUAGMIRE, 100, 5, 0, 0, 0, 3000, SCSTART_NOAVOID);

	// 3. Ferimento Crítico (Critical Wound) no lugar do Bleeding
	// Chance de 17% (Nv 1) a 35% (Nv 10), dura 6 segundos
	// val1 (nível): Nv 1 a 3 (reduz cura recebida em 20%, 40% ou 60%)
	int32 wound_rate = 15 + (skill_lv * 2);
	int32 wound_lv = 1 + (skill_lv / 4);
	sc_start(src, target, SC_CRITICALWOUND, wound_rate, wound_lv, 6000);

	// 4. Deixa o Ninja invisível (Hiding)
	sc_start(src, src, SC_HIDING, 100, skill_lv, skill_get_time(getSkillId(), skill_lv));
}

void SkillVanishingSlash::calculateSkillRatio(const Damage* wd, const block_list* src, const block_list* target, uint16 skill_lv, int32& base_skillratio, int32 mflag) const {
#ifdef RENEWAL
	base_skillratio += 20 * skill_lv;
#else
	base_skillratio += 10 * skill_lv;
#endif
}
