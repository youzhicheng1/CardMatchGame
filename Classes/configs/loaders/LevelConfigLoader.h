#ifndef __LEVEL_CONFIG_LOADER_H__
#define __LEVEL_CONFIG_LOADER_H__

#include "configs/models/LevelConfig.h"

class LevelConfigLoader {
public:
	static LevelConfig* loadLevelConfig(int levelId);
private:
	static LevelConfig* parseFromJson(const std::string& jsonstr);
};
#endif