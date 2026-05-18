#include "models/GameModel.h"

GameModel* GameModel::create() {
	GameModel* model = new (std::nothrow) GameModel();
	if (model) {
		model->_trayCard = nullptr;
		model->autorelease();
	}
	return model;
}
void GameModel::addPlayFieldCard(CardModel* card){
	_playFieldCards.pushBack(card);
}

void GameModel::removePlayFieldCard(int cardId){
	for (auto it = _playFieldCards.begin(); it != _playFieldCards.end(); ++it) {
		if ((*it)->getCardId() == cardId) {
			_playFieldCards.erase(it);
			return;
		}
	}
}

void GameModel::setTrayCard(CardModel* card){
	if (_trayCard) {
		_removedCards.pushBack(_trayCard);
	}
	_trayCard = card;
}

void GameModel::restoreTrayCard(CardModel* card){
	_trayCard = card;
}

void GameModel::addStackCard(CardModel* card){
	_stackCards.pushBack(card);
}

CardModel* GameModel::popStackCard(){
	if (_stackCards.empty()) return nullptr;
	CardModel* card = _stackCards.back();
	_stackCards.popBack();
	return card;
}

bool GameModel::isStackEmpty() const{
	return _stackCards.empty();
}

void GameModel::removeFromRemovedCards(int cardId){
	for (auto it = _removedCards.begin(); it != _removedCards.end(); ++it) {
		if ((*it)->getCardId() == cardId) {
			_removedCards.erase(it);
			return;
		}
	}
}

CardModel* GameModel::getCardById(int cardId) const{
	for (auto* card : _playFieldCards)
		if (card->getCardId() == cardId) return card;
	for (auto* card : _stackCards)
		if (card->getCardId() == cardId) return card;
	if (_trayCard && _trayCard->getCardId() == cardId) return _trayCard;
	for (auto* card : _removedCards)
		if (card->getCardId() == cardId) return card;
	return nullptr;
}
