# CardMatchGame - 纸牌匹配消除游戏

基于 **Cocos2d-x 3.17 + C++** 的纸牌匹配消除游戏。玩家点击主牌区的牌，与底牌进行点数匹配消除，支持从备用牌堆抽牌和多步回退操作。

## 游戏截图

（替换为实际运行截图）

## 核心玩法

| 区域 | 说明 |
|------|------|
| **主牌区** (1080×1500) | 显示待消除的牌面，翻开的牌可直接点击操作 |
| **底牌区** | 接收匹配的牌，作为匹配目标 |
| **备用牌堆** | 点击抽取新牌替换底牌，直到备用牌耗尽 |

### 匹配规则

- 点击主牌区翻开的牌，与底牌**点数差 1**即可匹配（A=1, 2, 3, ..., J=11, Q=12, K=13）
- 无花色限制：♣♠♥♦ 任意花色均可匹配
- 主牌区无可匹配时，从备用牌堆翻一张新底牌
- 支持**多步回退**，逐步还原操作

## 项目架构（MVC）

```
Classes/
├── configs/
│   ├── models/LevelConfig.h          # 关卡配置数据结构 + 卡片枚举
│   └── loaders/LevelConfigLoader.h   # JSON 关卡文件加载器
├── models/
│   ├── CardModel.h                   # 单张卡牌运行时数据模型
│   ├── GameModel.h                   # 游戏全局数据模型（主牌区/底牌/备用堆）
│   └── UndoModel.h                   # 回退数据模型
├── views/
│   ├── CardView.h                    # 单张卡牌视图（触摸检测 + 渲染）
│   └── GameView.h                    # 游戏主视图（三大区域布局 + 动画）
├── controllers/
│   ├── GameController.h              # 总控制器（初始化 + 协调子控制器）
│   ├── PlayFieldController.h         # 主牌区控制器（匹配逻辑）
│   └── StackController.h             # 备用牌堆控制器（抽牌逻辑）
├── managers/
│   └── UndoManager.h                 # 撤销管理器（记录/回退）
├── services/
│   ├── GameModelFromLevelGenerator.h # 关卡配置 → 运行时模型转换
│   └── MatchService.h                # 匹配规则服务
└── utils/
    ├── GameConstants.h               # 游戏常量（分辨率、区域尺寸）
    └── CardUtils.h                   # 卡牌工具函数
```

### 分层职责

| 层 | 职责 | 禁止 |
|----|------|------|
| **configs** | 静态配置数据结构与加载 | 不持有运行时状态 |
| **models** | 运行时动态数据，支持序列化 | 不包含 UI 逻辑 |
| **views** | UI 展示与用户输入捕获 | 不包含业务逻辑 |
| **controllers** | 业务逻辑，协调 Model 和 View | - |
| **managers** | 作为 Controller 成员，管理特定功能 | 禁止单例，禁止反向依赖 Controller |
| **services** | 无状态服务，纯函数处理 | 禁止持有数据 |
| **utils** | 通用常量与工具 | 不涉及业务逻辑 |

## 核心调用链路

### 游戏启动

```
HelloWorld::init()
  └── GameController::startGame()
        ├── LevelConfigLoader::loadLevelConfig(levelId)   // 读 JSON 配置
        ├── GameModelFromLevelGenerator::generateGameModel() // 配置→模型
        ├── GameView::create()                              // 创建视图
        ├── PlayFieldController + StackController 创建     // 子控制器
        ├── initPlayField() → CardView::create() × N       // 创建主牌区卡牌
        ├── initTray()                                      // 初始化底牌
        └── initStack()                                     // 初始化备用堆
```

### 点击匹配

```
用户点击卡牌
  → CardView 触摸监听器命中检测
  → 回调通知 PlayFieldController::handleCardClick()
  → isMatchable(): abs(faceValueA - faceValueB) == 1
  → 匹配成功:
      ├── UndoManager::recordMatch()  记录撤销
      ├── GameModel 更新数据
      └── GameView::playMatchAnimation() MoveTo 平移动画
```

### 回退操作

```
用户点击 Undo
  → GameController::handleUndoClick()
  → UndoManager::popUndo()
  → 根据操作类型恢复:
      ├── UNDO_MATCH: 底牌移回主牌区原位置
      └── UNDO_STACK_DRAW: 底牌放回备用堆
  → GameView::playUndoAnimation() 回退动画
```

## 技术栈

- **语言**：C++11/14
- **引擎**：Cocos2d-x 3.17
- **构建**：CMake 3.x
- **IDE**：Visual Studio 2022 (Win32)
- **JSON 解析**：rapidjson（引擎内置）

## 编译运行

### 环境要求

- Visual Studio 2022（安装"使用 C++ 的桌面开发"工作负载）
- CMake 3.x（加入系统 PATH）
- Cocos2d-x 3.17（引擎目录需与 CMakeLists.txt 中路径一致）

### 构建步骤

```bash
cd CardMatchGame
mkdir build && cd build
cmake .. -G "Visual Studio 17 2022" -A Win32
```

用 Visual Studio 打开 `build/CardMatchGame.sln`，设为启动项目，F5 运行。

### 常见问题

| 问题 | 解决 |
|------|------|
| CMake 找不到 Visual Studio | 确认安装了 VS2022 + "使用 C++ 的桌面开发" |
| 编译报错找不到头文件 | 检查 CMakeLists.txt 是否包含新文件，重新运行 cmake |
| 运行时缺少 DLL | 将引擎 `build/` 下 .dll 复制到程序运行目录 |
| JSON 解析崩溃 | 确认 `levels/level_1.json` 路径正确且格式合法 |

## 新增关卡

在 `Resources/levels/` 下创建 `level_N.json`：

```json
{
    "Playfield": [
        {"CardFace": 12, "CardSuit": 0, "Position": {"x": 250, "y": 1000}},
        {"CardFace": 2,  "CardSuit": 0, "Position": {"x": 300, "y": 800}}
    ],
    "Stack": [
        {"CardFace": 0, "CardSuit": 2, "Position": {"x": 0, "y": 0}}
    ]
}
```

**字段说明**：
- `CardFace`：点数，0=A, 1=2, ..., 12=K
- `CardSuit`：花色，0=♣梅花, 1=♦方块, 2=♥红桃, 3=♠黑桃
- `Position`：卡牌在屏幕上的坐标 (x, y)

## 设计分辨率

- 设计分辨率：1080 × 2080
- 主牌区：1080 × 1500
- 底部牌堆区：1080 × 580

## 开发过程

本项目 5 天从零完成，踩坑记录和架构详解见 [纸牌游戏-面试经验总结.md](../纸牌游戏-面试经验总结.md)。

## License

MIT
