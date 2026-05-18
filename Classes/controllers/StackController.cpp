#include "controllers/StackController.h"

USING_NS_CC;

StackController* StackController::create(GameModel* model, GameView* view, UndoManager* undoMgr)
{
    StackController* ctrl = new (std::nothrow) StackController();
    if (ctrl)
    {
        ctrl->_gameModel = model;
        ctrl->_gameView = view;
        ctrl->_undoManager = undoMgr;
        ctrl->autorelease();
    }
    return ctrl;
}

void StackController::handleStackClick()
{
    if (_gameModel->isStackEmpty()) return;

    CardModel* oldTray = _gameModel->getTrayCard();

    CardView* oldTrayView = _gameView->getCardViewById(oldTray->getCardId());
    if (oldTrayView) {
        oldTrayView->setVisible(false);
    }

    _undoManager->recordDrawFromStack(oldTray->getCardId());

    CardModel* newCard = _gameModel->popStackCard();
    newCard->setFaceUp(true);
    _gameModel->setTrayCard(newCard);

    CardView* newCardView = _gameView->getCardViewById(newCard->getCardId());
    if (newCardView) {
        newCardView->retain();
        newCardView->removeFromParent();
        _gameView->getTrayNode()->addChild(newCardView);
        newCardView->setupTouchListener();
        newCardView->release();

        newCardView->removeAllChildren();
        CardView::applyFaceUpDisplay(newCardView, newCard);

        auto moveTo = MoveTo::create(0.3f, _gameView->getTrayPosition());
        newCardView->runAction(moveTo);
    }
}
