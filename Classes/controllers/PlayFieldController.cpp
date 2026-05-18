#include "controllers/PlayFieldController.h"
#include <cmath>

USING_NS_CC;

PlayFieldController* PlayFieldController::create(GameModel* model, GameView* view, UndoManager* undoMgr)
{
    PlayFieldController* ctrl = new (std::nothrow) PlayFieldController();
    if (ctrl) {
        ctrl->_gameModel = model;
        ctrl->_gameView = view;
        ctrl->_undoManager = undoMgr;
        ctrl->autorelease();
    }
    return ctrl;
}

void PlayFieldController::handleCardClick(int cardId)
{
    CCLOG("handleCardClick: cardId=%d", cardId);

    CardModel* clickedCard = _gameModel->getCardById(cardId);
    CardModel* trayCard = _gameModel->getTrayCard();

    if (!clickedCard) {
        CCLOG("  clickedCard is null");
        return;
    }
    if (!trayCard) {
        CCLOG("  trayCard is null");
        return;
    }
    if (!clickedCard->isFaceUp()) {
        CCLOG("  card is face-down, ignoring");
        return;
    }

    CCLOG("  clicked=%d tray=%d", clickedCard->getFaceValue(), trayCard->getFaceValue());

    if (isMatchable(clickedCard, trayCard)) {
        CCLOG("  MATCH!");
        replaceTrayWithPlayfieldCard(cardId);
    } else {
        CCLOG("  no match (diff=%d)", std::abs(clickedCard->getFaceValue() - trayCard->getFaceValue()));
    }
}

bool PlayFieldController::isMatchable(CardModel* a, CardModel* b)
{
    return std::abs(a->getFaceValue() - b->getFaceValue()) == 1;
}

void PlayFieldController::replaceTrayWithPlayfieldCard(int cardId)
{
    CardModel* clickedCard = _gameModel->getCardById(cardId);
    CardModel* oldTrayCard = _gameModel->getTrayCard();

    _undoManager->recordMatch(cardId, oldTrayCard->getCardId(), clickedCard->getPosition());

    CardView* oldTrayView = _gameView->getCardViewById(oldTrayCard->getCardId());
    if (oldTrayView) {
        oldTrayView->setVisible(false);
    }

    _gameModel->removePlayFieldCard(cardId);
    _gameModel->setTrayCard(clickedCard);
    clickedCard->setPosition(_gameView->getTrayPosition());

    _gameView->playMatchAnimation(cardId, [this]() {
        checkGameOver();
    });
}

void PlayFieldController::checkGameOver()
{
    if (_gameModel->getPlayFieldCards().empty()) {
        auto winLabel = Label::createWithSystemFont("YOU WIN!", "Arial", 72);
        winLabel->setPosition(Vec2(540, 1040));
        winLabel->setTextColor(Color4B(255, 255, 0, 255));
        _gameView->addChild(winLabel, 100);

        auto subLabel = Label::createWithSystemFont("All cards cleared", "Arial", 32);
        subLabel->setPosition(Vec2(540, 940));
        subLabel->setTextColor(Color4B(255, 255, 255, 255));
        _gameView->addChild(subLabel, 100);
    }
}
