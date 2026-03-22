#include "ScriptMgr.h"
#include "Player.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "DBCStores.h"
#include "Item.h"
#include "Chat.h"
#include "Util.h"
#include <string>

class master_crafter_player : public PlayerScript
{
public:
    master_crafter_player() : PlayerScript("master_crafter_player") { }

    void OnPlayerSpellCast(Player* player, Spell* spell, bool /*skipCheck*/) override
    {
        if (!player || !spell) return;

        SpellInfo const* spellInfo = spell->GetSpellInfo();
        bool isCrafting = false;
        uint32 createdItemID = 0;

        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
        {
            if (spellInfo->Effects[i].Effect == SPELL_EFFECT_CREATE_ITEM ||
                spellInfo->Effects[i].Effect == 104)
            {
                isCrafting = true;
                createdItemID = spellInfo->Effects[i].ItemType;
                break;
            }
        }

        if (isCrafting && createdItemID != 0)
        {
            uint32 spellId = spellInfo->Id;
            SkillLineAbilityMapBounds bounds = sSpellMgr->GetSkillLineAbilityMapBounds(spellId);

            uint32 skillId = 0;
            uint32 yellowLevel = 0;
            uint32 grayLevel = 0;

            for (auto itr = bounds.first; itr != bounds.second; ++itr)
            {
                SkillLineAbilityEntry const* entry = itr->second;
                // AQUÍ ESTÁN LOS CAMBIOS CON LOS NOMBRES EXACTOS DE TU SERVIDOR
                if (entry && entry->MinSkillLineRank > 0)
                {
                    skillId = entry->SkillLine;
                    yellowLevel = entry->TrivialSkillLineRankLow;
                    grayLevel = entry->TrivialSkillLineRankHigh;
                    break;
                }
            }

            // El resto del código se mantiene exactamente igual...
            uint32 playerSkill = skillId > 0 ? player->GetSkillValue(skillId) : 999;

            uint32 chanceX3 = 1;
            uint32 chanceX2 = 10;
            uint32 chanceConservation = 5;
            std::string colorName = "Naranja";

            if (playerSkill >= grayLevel)
            {
                chanceX3 = 10;
                chanceX2 = 30;
                chanceConservation = 20;
                colorName = "Gris";
            }
            else if (playerSkill >= yellowLevel)
            {
                uint32 greenLevel = (yellowLevel + grayLevel) / 2;
                if (playerSkill >= greenLevel)
                {
                    chanceX3 = 8;
                    chanceX2 = 20;
                    chanceConservation = 12;
                    colorName = "Verde";
                }
                else
                {
                    chanceX3 = 5;
                    chanceX2 = 15;
                    chanceConservation = 10;
                    colorName = "Amarillo";
                }
            }

            bool procConservation = (urand(1, 100) <= chanceConservation);
            uint32 rollMulticraft = urand(1, 100);
            bool triggeredVisual = false;

            if (rollMulticraft <= chanceX3)
            {
                player->AddItem(createdItemID, 2);
                std::string msg = "|cff00ff00¡Crafteo Épico (" + colorName + ")! Tu maestría generó 2 copias extra.|r";
                ChatHandler(player->GetSession()).PSendSysMessage(msg.c_str());
                triggeredVisual = true;
            }
            else if (rollMulticraft <= (chanceX3 + chanceX2))
            {
                player->AddItem(createdItemID, 1);
                std::string msg = "|cff00ff00¡Crafteo Maestro (" + colorName + ")! Tu maestría generó 1 copia extra.|r";
                ChatHandler(player->GetSession()).PSendSysMessage(msg.c_str());
                triggeredVisual = true;
            }

            if (procConservation)
            {
                bool savedSomething = false;
                for (uint8 i = 0; i < MAX_SPELL_REAGENTS; ++i)
                {
                    int32 reagentID = spellInfo->Reagent[i];
                    int32 requiredCount = spellInfo->ReagentCount[i];

                    if (reagentID > 0 && requiredCount > 0)
                    {
                        uint32 maxReturn = (requiredCount * 75) / 100;
                        if (maxReturn == 0) maxReturn = 1;
                        uint32 returnCount = urand(1, maxReturn);

                        player->AddItem(reagentID, returnCount);
                        savedSomething = true;
                    }
                }

                if (savedSomething)
                {
                    std::string msg = "|cff00ccff¡Ahorro maestro (" + colorName + ")! Has recuperado materiales.|r";
                    ChatHandler(player->GetSession()).PSendSysMessage(msg.c_str());
                    triggeredVisual = true;
                }
            }

            if (triggeredVisual)
            {
                // Inyectamos el aura dorada directamente para evitar errores de armas o casteo
                player->AddAura(47230, player);
            }
        }
    }
};

void AddMasterCrafterScripts()
{
    new master_crafter_player();
}
