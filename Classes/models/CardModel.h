#ifndef __CARD_MODEL_H__
#define __CARD_MODEL_H__

#include "cocos2d.h"
#include "configs/models/LevelConfig.h"

class CardModel :public cocos2d::Ref {
public:
	//创建卡牌
	static CardModel* create(int cardId, CardFaceType face, CardSuitType suit,
		const cocos2d::Vec2& position, bool isFaceUp);

	//get
	int getCardId () const { return _cardId; }
	CardFaceType getFace () const { return _face; }
	CardSuitType getSuit () const { return _suit; }
	cocos2d::Vec2 getPosition() const { return _position; }
	bool isFaceUp() const { return _isFaceUp; }
	//set
	void setPosition(const cocos2d::Vec2& pos) { _position = pos; }
	void setFaceUp(bool faceup) { _isFaceUp = faceup; }

	//获取点数
	int getFaceValue() const { return static_cast<int>(_face) + 1; }

private:
	int _cardId;            // 唯一ID
	CardFaceType _face;     // 点数类型
	CardSuitType _suit;     // 花色类型
	cocos2d::Vec2 _position;// 位置
	bool _isFaceUp;         // 是否正面朝上
};

#endif