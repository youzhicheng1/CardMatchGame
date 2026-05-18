#include "controllers/GameController.h"

USING_NS_CC;

GameController* GameController::create() {
    GameController* ctrl = new (std::nothrow) GameController();
    if (ctrl) {
        ctrl->autorelease();
    }
    return ctrl;
}

void GameController::startGame(int levelId, Scene* scene) {
    LevelConfig* config = LevelConfigLoader::loadLevelConfig(levelId);
    if (!config) return;

    _gameModel = GameModelFromLevelGenerator::generateGameModel(config);
    _gameModel->retain();

    _undoManager = UndoManager::create();
    _undoManager->retain();

    _gameView = GameView::create();
    if (!_gameView) return;
    scene->addChild(_gameView);

    _playFieldController = PlayFieldController::create(_gameModel, _gameView, _undoManager);
    _playFieldController->retain();
    _stackController = StackController::create(_gameModel, _gameView, _undoManager);
    _stackController->retain();

    // Touch areas: tap stack area to draw, tap tray area to undo
    _gameView->setupStackTouch([this]() { onStackClick(); });
    _gameView->setupTrayTouch([this]() { handleUndoClick(); });

    initPlayField();
    initTray();
    initStack();
}

void GameController::handleUndoClick() {
    if (!_undoManager->hasUndoRecord()) return;
    auto record = _undoManager->popUndo();

    switch (record.type) {
        case UndoManager::UNDO_MATCH: {
            CardModel* currentTray = _gameModel->getTrayCard();
            CardModel* oldTray = _gameModel->getCardById(record.secondaryCardId);
            CardView* oldTrayView = _gameView->getCardViewById(oldTray->getCardId());

            currentTray->setPosition(record.originalPos);
            _gameModel->addPlayFieldCard(currentTray);
            _gameModel->restoreTrayCard(oldTray);
            _gameModel->removeFromRemovedCards(oldTray->getCardId());

            if (oldTrayView) oldTrayView->setVisible(true);
            _gameView->playUndoAnimation(currentTray->getCardId(), record.originalPos, nullptr);
            break;
        }
        case UndoManager::UNDO_STACK_DRAW: {
            CardModel* currentTray = _gameModel->getTrayCard();
            CardModel* oldTray = _gameModel->getCardById(record.secondaryCardId);
            CardView* oldTrayView = _gameView->getCardViewById(oldTray->getCardId());

            _gameModel->addStackCard(currentTray);
            _gameModel->restoreTrayCard(oldTray);
            _gameModel->removeFromRemovedCards(oldTray->getCardId());

            if (oldTrayView) oldTrayView->setVisible(true);
            break;
        }
    }
}

void GameController::onStackClick() {
    if (_stackController) _stackController->handleStackClick();
}

void GameController::initPlayField() {
    for (auto* cardModel : _gameModel->getPlayFieldCards()) {
        CardView* cardView = CardView::create(cardModel);
        cardView->setOnClickCallback([this](int cardId) {
            _playFieldController->handleCardClick(cardId);
        });
        _gameView->addCardToPlayField(cardView);
    }
}

void GameController::initTray() {
    CardModel* trayCard = _gameModel->getTrayCard();
    if (trayCard) {
        CardView* cardView = CardView::create(trayCard);
        _gameView->setTrayCardView(cardView);
    }
}

void GameController::initStack() {
    auto stackCards = _gameModel->getStackCards();
    int index = 0;
    for (auto* cardModel : stackCards) {
        CardView* cardView = CardView::create(cardModel);
        cardView->setPosition(Vec2(920 + index * 3, 200 + index * 2));
        _gameView->addCardToStack(cardView);
        index++;
    }
}
