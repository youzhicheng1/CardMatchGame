#ifndef __GAME_MODEL_H__
#define __GAME_MODEL_H__


#include "cocos2d.h"
#include "models/CardModel.h"

class GameModel :public cocos2d::Ref {
public:
	static GameModel* create();

	//��ȡ����
	cocos2d::Vector<CardModel*> getPlayFieldCards() const { return _playFieldCards; }
	CardModel* getTrayCard() const { return _trayCard; }
	cocos2d::Vector<CardModel*> getStackCards() const { return _stackCards; }

	//����
	void addPlayFieldCard(CardModel* card);
	void removePlayFieldCard(int cardId);
	void setTrayCard(CardModel* card);
	void restoreTrayCard(CardModel* card);
	void removeFromRemovedCards(int cardId);
	void addStackCard(CardModel* card);
	CardModel* popStackCard();
	bool isStackEmpty() const;
	CardModel* getCardById(int cardId) const;

private:
	cocos2d::Vector<CardModel*> _playFieldCards;//主牌区卡牌
	CardModel* _trayCard;//当前底牌
	cocos2d::Vector<CardModel*> _stackCards;//备用牌堆
	cocos2d::Vector<CardModel*> _removedCards;//被替换掉的牌（用于撤销找回）
};

#endif