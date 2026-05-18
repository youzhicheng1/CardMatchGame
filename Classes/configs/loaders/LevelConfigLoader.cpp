#include "LevelConfigLoader.h"
#include "json/rapidjson.h"
#include "json/document.h"

USING_NS_CC;
using namespace rapidjson;

LevelConfig* LevelConfigLoader::loadLevelConfig(int levelId)
{
	//拼接文件路径 
	std::string filePath = StringUtils::format("levels/level_%d.json", levelId);

	//读取文件内容
	std::string jsonStr = FileUtils::getInstance()->getStringFromFile(filePath);

	if (jsonStr.empty()) {
		CCLOG("Failed to load level config: %s", filePath.c_str());
		return nullptr;
	}

	return parseFromJson(jsonStr);
}

LevelConfig* LevelConfigLoader::parseFromJson(const std::string& jsonStr)
{
	Document doc;
	doc.Parse(jsonStr.c_str());

	if (doc.HasParseError()) {
		CCLOG("JSON prase error!");
		return nullptr;
	}

	LevelConfig* config = new (std::nothrow) LevelConfig();
	config->levelId = 1;


	//解析主牌区
	const rapidjson::Value& playfield = doc["Playfield"];
	for (SizeType i = 0; i < playfield.Size(); i++) {
		CardConfigItem item;
		item.cardFace = playfield[i]["CardFace"].GetInt();
		item.cardSuit = playfield[i]["CardSuit"].GetInt();
		item.posX = playfield[i]["Position"]["x"].GetFloat();
		item.posY = playfield[i]["Position"]["y"].GetFloat();
		config->playfield.push_back(item);
	}

	//解析备用牌堆
	const rapidjson::Value& stack = doc["Stack"];
	for (SizeType i = 0; i < stack.Size(); i++) {
		CardConfigItem item;
		item.cardFace = stack[i]["CardFace"].GetInt();
		item.cardSuit = stack[i]["CardSuit"].GetInt();
		item.posX = stack[i]["Position"]["x"].GetFloat();
		item.posY = stack[i]["Position"]["y"].GetFloat();
		config->stack.push_back(item);
	}

	return config;
}
