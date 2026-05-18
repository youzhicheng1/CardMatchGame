#include "GameModelFromLevelGenerator.h"

GameModel* GameModelFromLevelGenerator::generateGameModel(LevelConfig* config){
	GameModel* gamemodel = GameModel::create();
	int cardId = 0;

	//生成主牌区卡牌
	for (auto& item : config->playfield) {
		CardModel* card = CardModel::create(
			cardId++,
			static_cast<CardFaceType>(item.cardFace),
			static_cast<CardSuitType>(item.cardSuit),
			cocos2d::Vec2(item.posX, item.posY),
			true
		);
		gamemodel->addPlayFieldCard(card);
	}


	//生成备用牌堆卡牌（背面朝上）
	for (auto& item : config->stack) {
		CardModel* card = CardModel::create(
			cardId++,
			static_cast<CardFaceType>(item.cardFace),
			static_cast<CardSuitType>(item.cardSuit),
			cocos2d::Vec2(item.posX,item.posY),
			false//背面朝上
		);
		gamemodel->addStackCard(card);
	}

	//把牌堆的第一张拿出来作为初始卡牌
	//也就是翻到正面
	CardModel* initialTray = gamemodel->popStackCard();
	if (initialTray) {
		initialTray->setFaceUp(true);
		initialTray->setPosition(cocos2d::Vec2(540, 290));
		gamemodel->setTrayCard(initialTray);
	}

	return gamemodel;
}
