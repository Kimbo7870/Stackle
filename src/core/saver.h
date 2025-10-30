/*
 * saver.h
 *
 *  Created on: Oct 20, 2025
 *      Author: jyeun
 *
 *      Saves various aspects of the game to a json file
 */

#ifndef SRC_CORE_SAVER_H_
#define SRC_CORE_SAVER_H_
#pragma once
#include "save_data.h"
#include <filesystem>
#include <optional>

class Saver {
public:
    // write SaveData -> JSON file
    static bool save(const SaveData& data,
                     const std::filesystem::path& file);

    // read JSON file -> SaveData
    // std::optional so we can return "nothing" if the file is missing/bad
    static std::optional<SaveData> load(const std::filesystem::path& file);
};


#endif /* SRC_CORE_SAVER_H_ */
