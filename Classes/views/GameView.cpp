#include "views/GameView.h"
#include "2d/CCLayer.h"

USING_NS_CC;

bool GameView::init() {
    if (!Layer::init()) return false;

    _bottomBg = LayerColor::create(Color4B(30, 30, 60, 255));
    if (_bottomBg) {
        _bottomBg->setContentSize(Size(kStackAreaWidth, kStackAreaHeight));
        _bottomBg->setPosition(Vec2(0, 0));
        this->addChild(_bottomBg);
    }

    _playFieldNode = Node::create();
    _playFieldNode->setPosition(Vec2(0, kStackAreaHeight));
    this->addChild(_playFieldNode);

    _trayNode = Node::create();
    _trayNode->setPosition(Vec2(0, 0));
    this->addChild(_trayNode);

    _stackNode = Node::create();
    _stackNode->setPosition(Vec2(0, 0));
    this->addChild(_stackNode);

    _playFieldBg = LayerColor::create(Color4B(0, 100, 0, 255));
    if (_playFieldBg) {
        _playFieldBg->setContentSize(Size(kPlayFieldWidth, kPlayFieldHeight));
        _playFieldBg->setPosition(Vec2(0, kStackAreaHeight));
        this->addChild(_playFieldBg, -1);
    }

    // Undo button (bottom-left)
    auto undoBtn = LayerColor::create(Color4B(180, 60, 60, 255), 150, 70);
    undoBtn->setPosition(Vec2(60, 80));
    this->addChild(undoBtn, 10);
    auto undoLabel = Label::createWithSystemFont("UNDO", "Arial", 30);
    undoLabel->setPosition(Vec2(135, 115));
    undoLabel->setTextColor(Color4B(255, 255, 255, 255));
    this->addChild(undoLabel, 11);

    // Draw button (bottom-right)
    auto drawBtn = LayerColor::create(Color4B(60, 120, 60, 255), 150, 70);
    drawBtn->setPosition(Vec2(870, 80));
    this->addChild(drawBtn, 10);
    auto drawLabel = Label::createWithSystemFont("DRAW", "Arial", 30);
    drawLabel->setPosition(Vec2(945, 115));
    drawLabel->setTextColor(Color4B(255, 255, 255, 255));
    this->addChild(drawLabel, 11);

    return true;
}

void GameView::addCardToPlayField(CardView* cardView){
    if (!cardView) return;
    _playFieldNode->addChild(cardView);
    _cardViewMap[cardView->getCardId()] = cardView;
}

void GameView::setTrayCardView(CardView* cardView){
    if (!cardView) return;
    _trayNode->addChild(cardView);
    _cardViewMap[cardView->getCardId()] = cardView;
}

void GameView::addCardToStack(CardView* cardView){
    if (!cardView) return;
    _stackNode->addChild(cardView);
    _cardViewMap[cardView->getCardId()] = cardView;
}

void GameView::setupStackTouch(std::function<void()> onTap) {
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(false);
    listener->onTouchBegan = [](Touch* touch, Event*)->bool {
        Vec2 pos = touch->getLocation();
        return Rect(870, 80, 150, 70).containsPoint(pos);
    };
    listener->onTouchEnded = [onTap](Touch*, Event*) { onTap(); };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
}

void GameView::setupTrayTouch(std::function<void()> onTap) {
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(false);
    listener->onTouchBegan = [](Touch* touch, Event*)->bool {
        Vec2 pos = touch->getLocation();
        return Rect(60, 80, 150, 70).containsPoint(pos);
    };
    listener->onTouchEnded = [onTap](Touch*, Event*) { onTap(); };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
}

void GameView::playMatchAnimation(int cardId, std::function<void()> callback){
    CardView* cardView = getCardViewById(cardId);
    if (!cardView) { if (callback) callback(); return; }
    cardView->retain();
    cardView->removeFromParent();
    _trayNode->addChild(cardView);
    cardView->setupTouchListener();
    cardView->release();
    auto moveTo = MoveTo::create(0.3f, getTrayPosition());
    if (callback) {
        cardView->runAction(Sequence::create(moveTo, CallFunc::create(callback), nullptr));
    } else {
        cardView->runAction(moveTo);
    }
}

void GameView::playUndoAnimation(int cardId, const cocos2d::Vec2& to, std::function<void()> callback)
{
    CardView* cardView = getCardViewById(cardId);
    if (!cardView) { if (callback) callback(); return; }
    cardView->retain();
    cardView->removeFromParent();
    _playFieldNode->addChild(cardView);
    cardView->setupTouchListener();
    cardView->release();
    auto moveTo = MoveTo::create(0.3f, to);
    if (callback) {
        cardView->runAction(Sequence::create(moveTo, CallFunc::create(callback), nullptr));
    } else {
        cardView->runAction(moveTo);
    }
}

CardView* GameView::getCardViewById(int cardId){
    auto it = _cardViewMap.find(cardId);
    if (it != _cardViewMap.end()) return it->second;
    return nullptr;
}
