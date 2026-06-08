# 俄罗斯方块游戏 (Tetris)

基于 C++ 和 SDL2 开发的经典俄罗斯方块游戏，支持 WebAssembly 浏览器运行和本地桌面运行两种模式。

---

## How to Run

### 方式一：Docker 容器运行（推荐，无需安装依赖）

```bash
# 克隆项目
git clone <repository-url>
cd 1172

# 构建并启动（首次构建约需 1-2 分钟）
docker compose up --build -d

# 查看运行状态
docker compose ps

# 停止服务
docker compose down
```

**访问地址**: http://localhost:8083

### 方式二：本地桌面版运行（原生 C++ 版本）

#### macOS

```bash
# 安装依赖
brew install cmake sdl2

# 可选：安装 SDL_ttf 获得更好的字体渲染
brew install sdl2_ttf

# 编译
cd tetris-game
mkdir build && cd build
cmake .. -DUSE_SDL_TTF=ON  # 如果安装了 sdl2_ttf
# 或
cmake ..  # 使用内置像素字体

make -j$(sysctl -n hw.ncpu)

# 运行
./tetris
```

#### Ubuntu / Debian

```bash
# 安装依赖
sudo apt-get update
sudo apt-get install -y cmake libsdl2-dev

# 可选：安装 SDL_ttf
sudo apt-get install -y libsdl2-ttf-dev

# 编译
cd tetris-game
mkdir build && cd build
cmake .. -DUSE_SDL_TTF=ON  # 如果安装了 libsdl2-ttf-dev
make -j$(nproc)

# 运行
./tetris
```

#### Fedora / CentOS / RHEL

```bash
# 安装依赖
sudo dnf install cmake SDL2-devel

# 可选：安装 SDL_ttf
sudo dnf install SDL2_ttf-devel

# 编译
cd tetris-game
mkdir build && cd build
cmake .. -DUSE_SDL_TTF=ON
make -j$(nproc)

# 运行
./tetris
```

#### Windows (MSYS2/MinGW)

```bash
# 在 MSYS2 MinGW64 终端中
pacman -S mingw-w64-x86_64-cmake mingw-w64-x86_64-SDL2

# 可选
pacman -S mingw-w64-x86_64-SDL2_ttf

# 编译
cd tetris-game
mkdir build && cd build
cmake .. -G "MinGW Makefiles" -DUSE_SDL_TTF=ON
mingw32-make

# 运行
./tetris.exe
```

### 方式三：本地 WebAssembly 编译

```bash
# 安装 Emscripten SDK
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk
./emsdk install latest
./emsdk activate latest
source ./emsdk_env.sh

# 编译项目
cd tetris-game
mkdir build && cd build
emcmake cmake ..
emmake make

# 本地预览（需要 HTTP 服务器，直接打开文件不行）
python3 -m http.server 8080
# 访问 http://localhost:8080/tetris.html
```

---

## Services

| 服务名称 | 端口 | 说明 |
|---------|------|------|
| tetris-game | 8083 | 俄罗斯方块游戏 (WebAssembly 版本) |

**Docker 访问地址**: http://localhost:8083  
**本地桌面版**: 直接运行编译产物 `./tetris`

---

## 题目内容
用C++开发一个桌面版俄罗斯方块游戏

使用 C++ 开发一个桌面版俄罗斯方块游戏，要求：
- 使用 C++ 和 SDL2 开发
- 支持 Docker 容器化部署
- 跨平台支持 (ARM64/AMD64)
- 可通过浏览器或本地桌面运行

---

## 游戏特性

### 核心玩法
- 🎮 经典俄罗斯方块机制
- 🧱 7种标准方块 (I, O, T, S, Z, J, L)
- 🔄 方块旋转与 Wall Kick 系统
- 👻 幽灵方块预览落点
- ⚡ 硬降（瞬间落地）
- 🎚️ 四档难度可调 (Easy/Normal/Hard/Expert)

### 游戏系统
- 📊 计分系统 (消行越多分数越高)
- 📈 等级系统 (随等级提升速度加快)
- 🔮 下一个方块预览
- ⏸️ 暂停/继续功能
- 🎯 可配置难度

### 难度设置

| 难度 | 初始速度 | 最高速度 | 升级所需行数 |
|------|----------|----------|--------------|
| Easy | 1200ms | 200ms | 15行 |
| Normal | 1000ms | 100ms | 10行 |
| Hard | 800ms | 80ms | 8行 |
| Expert | 600ms | 50ms | 5行 |

*在暂停或游戏结束界面按 D 键切换难度*

### 操作说明

| 按键 | 功能 |
|------|------|
| ← → | 左右移动 |
| ↑ | 旋转方块 |
| ↓ | 加速下落 |
| Space | 硬降（瞬间落地）|
| P | 暂停/继续 |
| R | 重新开始 |
| D | 切换难度（暂停/结束时）|
| ESC | 退出游戏（本地版）|

### 计分规则

| 消行数 | 基础分数 | 说明 |
|--------|----------|------|
| 1 行 | 100 分 | Single |
| 2 行 | 300 分 | Double |
| 3 行 | 500 分 | Triple |
| 4 行 | 800 分 | Tetris |

*实际得分 = 基础分数 × 当前等级*  
*硬降额外加分：每格 2 分*

---

## 技术架构

### 系统架构图

```
┌─────────────────────────────────────────────────────────────┐
│                      User Interface                          │
│  ┌────────────────────┐    ┌────────────────────────────┐   │
│  │   Web Browser      │    │   Desktop Application      │   │
│  │   (WebAssembly)    │    │   (Native C++)             │   │
│  └─────────┬──────────┘    └─────────────┬──────────────┘   │
└────────────┼────────────────────────────┼───────────────────┘
             │                            │
             ▼                            ▼
┌─────────────────────────────────────────────────────────────┐
│                    Game Engine (C++)                         │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────────┐   │
│  │    Game      │  │   Renderer   │  │     Board        │   │
│  │   Manager    │──│   System     │──│   & Tetromino    │   │
│  └──────────────┘  └──────────────┘  └──────────────────┘   │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────────┐   │
│  │   Config     │  │    Logger    │  │    Input         │   │
│  │   System     │  │    System    │  │    Handler       │   │
│  └──────────────┘  └──────────────┘  └──────────────────┘   │
└─────────────────────────────────────────────────────────────┘
             │
             ▼
┌─────────────────────────────────────────────────────────────┐
│                      SDL2 Layer                              │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────────┐   │
│  │   Video      │  │    Input     │  │   Timer          │   │
│  │   Subsystem  │  │   Subsystem  │  │   Subsystem      │   │
│  └──────────────┘  └──────────────┘  └──────────────────┘   │
└─────────────────────────────────────────────────────────────┘
```

### 代码架构

```
tetris-game/
├── CMakeLists.txt          # CMake 构建配置（支持多平台）
├── Dockerfile              # Docker 多阶段构建
├── shell.html              # WebAssembly HTML 模板
└── src/
    ├── main.cpp            # 程序入口（支持 Native/WASM）
    ├── game.h/cpp          # 游戏主逻辑与状态管理
    ├── board.h/cpp         # 游戏板逻辑
    ├── tetromino.h/cpp     # 方块类定义
    ├── renderer.h/cpp      # 渲染系统（分离的渲染逻辑）
    ├── config.h            # 配置系统（难度、参数）
    ├── logger.h            # 日志系统
    └── constants.h         # 游戏常量与颜色定义
```

### 技术栈

| 组件 | 技术选型 | 说明 |
|------|----------|------|
| 语言 | C++17 | 现代 C++ 特性 |
| 图形库 | SDL2 | 跨平台图形库 |
| 字体 | SDL_ttf (可选) | TrueType 字体支持 |
| WebAssembly | Emscripten | C++ 到 WASM 编译 |
| 容器化 | Docker | 多阶段构建 |
| Web 服务器 | nginx:alpine | 轻量级静态托管 |
| 构建工具 | CMake 3.16+ | 跨平台构建系统 |

### 设计模式

- **单例模式**: ConfigManager, Logger
- **组件分离**: Game (逻辑) + Renderer (渲染)
- **状态机**: GameState 管理游戏流程

---

## 项目结构

```
1172/
├── .alkaid-sop              # SOP 协议文件
├── .gitignore               # Git 忽略配置
├── docker-compose.yml       # Docker Compose 配置
├── README.md                # 项目文档
├── docs/
│   ├── Requirements.md      # 需求文档
│   ├── Roadmap.md           # 开发路线图
│   └── DesignSpec.md        # 设计规范
└── tetris-game/             # 游戏子项目
    ├── Dockerfile           # 多阶段构建配置
    ├── CMakeLists.txt       # CMake 构建配置
    ├── shell.html           # HTML 模板（美化）
    └── src/
        ├── main.cpp         # 程序入口
        ├── game.h/cpp       # 游戏引擎
        ├── board.h/cpp      # 游戏板
        ├── tetromino.h/cpp  # 方块类
        ├── renderer.h/cpp   # 渲染系统
        ├── config.h         # 配置系统
        ├── logger.h         # 日志系统
        └── constants.h      # 常量定义
```

---

## 构建选项

CMake 支持以下构建选项：

| 选项 | 默认值 | 说明 |
|------|--------|------|
| `USE_SDL_TTF` | OFF | 启用 SDL_ttf 字体渲染 |
| `BUILD_DEBUG` | OFF | 启用调试模式 |

```bash
# 示例：启用所有选项
cmake .. -DUSE_SDL_TTF=ON -DBUILD_DEBUG=ON
```

---

## Docker 多架构构建

```bash
# 启用 buildx（如果尚未启用）
docker buildx create --name multiarch --use

# 构建多架构镜像并推送
docker buildx build \
    --platform linux/amd64,linux/arm64 \
    -t your-registry/tetris-game:latest \
    --push \
    ./tetris-game
```

---

## 常见问题

### Q: Docker 构建失败？
A: 确保 Docker 已正确安装并运行，且有足够的磁盘空间。首次构建需要下载 Emscripten SDK 镜像（约 2GB）。

### Q: 本地编译找不到 SDL2？
A: 
- macOS: `brew install sdl2`
- Ubuntu: `sudo apt-get install libsdl2-dev`
- Fedora: `sudo dnf install SDL2-devel`

### Q: WebAssembly 版本无法在本地文件打开？
A: WebAssembly 需要通过 HTTP 服务器访问。使用 `python3 -m http.server 8080` 启动本地服务器。

### Q: 游戏画面卡顿？
A: 确保浏览器支持 WebGL 和 WebAssembly。建议使用 Chrome、Firefox 或 Edge 最新版本。

---

## License

MIT License

---

## 更新日志

### v1.0.0
- 初始版本
- 完整的俄罗斯方块游戏机制
- 支持 Docker 容器化部署
- 支持本地桌面运行
- 四档难度可调
- 粒子特效和屏幕震动
- 日志系统
