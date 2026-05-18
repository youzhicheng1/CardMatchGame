#include "HelloWorldScene.h"
#include "controllers/GameController.h"

USING_NS_CC;

Scene* HelloWorld::createScene()
{
    return HelloWorld::create();
}

bool HelloWorld::init()
{
    if (!Scene::init()) return false;

    auto director = Director::getInstance();
    auto glview = director->getOpenGLView();
    glview->setDesignResolutionSize(1080, 2080, ResolutionPolicy::FIXED_WIDTH);

    auto bg = LayerColor::create(Color4B(0, 50, 0, 255));
    this->addChild(bg, -10);

    std::string testJson = FileUtils::getInstance()->getStringFromFile("levels/level_1.json");
    if (testJson.empty()) {
        return true;
    }

    _gameController = GameController::create();
    if (!_gameController) return true;
    _gameController->retain();
    _gameController->startGame(1, this);

    return true;
}

void HelloWorld::menuCloseCallback(Ref* pSender)
{
    Director::getInstance()->end();
}
