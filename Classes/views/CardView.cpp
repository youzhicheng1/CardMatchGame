#include "views/CardView.h"
#include "2d/CCLayer.h"

USING_NS_CC;

CardView* CardView::create(const CardModel* model)
{
    CardView* view = new (std::nothrow) CardView();
    if (view && view->initWithModel(model))
    {
        view->autorelease();
        return view;
    }
    delete view;
    return nullptr;
}

void CardView::applyFaceUpDisplay(Node* node, const CardModel* model)
{
    float cardWidth = 60;
    float cardHeight = 90;

    auto bg = LayerColor::create(
        model->isFaceUp() ? Color4B(255, 255, 255, 255) : Color4B(100, 100, 200, 255),
        cardWidth, cardHeight);
    node->addChild(bg, -1);

    if (!model->isFaceUp()) return;

    // Face string
    int val = model->getFaceValue();
    std::string faceStr;
    if (val == 1) faceStr = "A";
    else if (val == 11) faceStr = "J";
    else if (val == 12) faceStr = "Q";
    else if (val == 13) faceStr = "K";
    else faceStr = StringUtils::format("%d", val);

    // Suit symbol
    std::string suitStr;
    bool isRed = false;
    switch (model->getSuit()) {
        case CST_CLUBS:    suitStr = "C"; break;
        case CST_DIAMONDS: suitStr = "D"; isRed = true; break;
        case CST_HEARTS:   suitStr = "H"; isRed = true; break;
        case CST_SPADES:   suitStr = "S"; break;
        default: break;
    }

    auto faceLabel = Label::createWithSystemFont(faceStr, "Arial", 22);
    faceLabel->setPosition(Vec2(cardWidth / 2, cardHeight / 2 + 10));
    faceLabel->setTextColor(isRed ? Color4B(200, 0, 0, 255) : Color4B(0, 0, 0, 255));
    node->addChild(faceLabel);

    auto suitLabel = Label::createWithSystemFont(suitStr, "Arial", 16);
    suitLabel->setPosition(Vec2(cardWidth / 2, cardHeight / 2 - 14));
    suitLabel->setTextColor(isRed ? Color4B(200, 0, 0, 255) : Color4B(0, 0, 0, 255));
    node->addChild(suitLabel);
}

bool CardView::initWithModel(const CardModel* model)
{
    if (!Node::init()) return false;

    _cardId = model->getCardId();
    setPosition(model->getPosition());
    setAnchorPoint(Vec2(0.5f, 0.5f));
    setContentSize(Size(60, 90));

    applyFaceUpDisplay(this, model);
    setupTouchListener();
    return true;
}

void CardView::setupTouchListener(){
    if (!_eventDispatcher) return;

    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);

    listener->onTouchBegan = [this](Touch* touch, Event* event)->bool {
        Vec2 touchPos = this->getParent()->convertTouchToNodeSpace(touch);
        Rect rect = Rect(
            this->getPositionX() - this->getContentSize().width / 2,
            this->getPositionY() - this->getContentSize().height / 2,
            this->getContentSize().width,
            this->getContentSize().height
        );
        return rect.containsPoint(touchPos);
    };

    listener->onTouchEnded = [this](Touch* touch, Event* event) {
        if (_onClickCallback) {
            _onClickCallback(_cardId);
        }
    };

    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
}
