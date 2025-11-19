/*
 * ThemeManager.cpp
 *
 *  Author:
 *
 *      Implementation of theme manager.
 */

#include "ThemeManager.h"
#include "core/theme.h"

std::string ThemeManager::s_id = "classic";

void ThemeManager::setSelected(const std::string& id){ s_id = id; }
const Theme& ThemeManager::current(){ return ThemeRegistry::get(s_id); }
const std::string& ThemeManager::currentId(){ return s_id; }
