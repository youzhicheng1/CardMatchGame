#include "models/CardModel.h"

CardModel* CardModel::create(int cardId, CardFaceType face, CardSuitType suit,
	const cocos2d::Vec2& position, bool isFaceUp) {
	CardModel* model = new (std::nothrow) CardModel();
	if (model) {
		model->_cardId = cardId;
		model->_face = face;
		model->_suit = suit;
		model->_position = position;
		model->_isFaceUp = isFaceUp;
		// 不用 autorelease — Vector pushBack 会 retain，移除时 Vector release
		// 作为 _trayCard 时靠 _removedCards 或调用方持有
	}

	return model;
}