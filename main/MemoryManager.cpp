// ==============================================================================
// === SYSTEM: MEMORY MANAGER DEFINITION (MemoryManager.cpp) - Rev. 01.00.00  ===
// ===  PHILOSOPHIE: Statische Initialisierung der 2-Zonen-SPA-Pointer     ===
// ===  by ikarus-1, alias P.Reinhardt                                        ===
// ==============================================================================
#include "MemoryManager.hpp"

WoMoModulData* MemoryManager::zone_b_ptr = nullptr;
ActiveZoneB MemoryManager::current_zone_b = ActiveZoneB::NONE;
