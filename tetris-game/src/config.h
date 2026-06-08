#ifndef CONFIG_H
#define CONFIG_H

#include <string>
#include <cstdio>

// 游戏难度预设
enum class Difficulty {
    Easy = 0,
    Normal = 1,
    Hard = 2,
    Expert = 3
};

// 游戏配置结构
struct GameConfig {
    // 窗口设置
    int windowWidth = 500;
    int windowHeight = 700;
    bool fullscreen = false;
    
    // 游戏区域
    int boardWidth = 10;
    int boardHeight = 20;
    int cellSize = 30;
    
    // 游戏区域位置
    int boardOffsetX = 30;
    int boardOffsetY = 80;
    
    // 侧边栏位置
    int sidebarX = 350;
    int previewY = 100;
    int scoreY = 360;
    int levelY = 450;
    int linesY = 540;
    
    // 预览区
    int previewSize = 120;        // 预览框宽度
    int previewHeight = 220;      // 预览框高度（可同时容纳两个方块）
    int previewCellSize = 25;
    
    // 难度相关配置
    Difficulty difficulty = Difficulty::Normal;
    int baseDropInterval = 1000;     // 基础下落间隔（毫秒）
    int minDropInterval = 100;       // 最小下落间隔
    int speedDecreasePerLevel = 80;  // 每级减少的间隔
    int linesPerLevel = 10;          // 升级所需消行数
    
    // 计分规则
    int scoreSingle = 100;
    int scoreDouble = 300;
    int scoreTriple = 500;
    int scoreTetris = 800;
    int hardDropBonus = 2;           // 硬降每格加分
    
    // 视觉效果
    bool showGhostPiece = true;
    bool enableAnimations = true;
    int clearAnimationFrames = 6;
    int clearAnimationInterval = 50; // 毫秒
    
    // 应用难度预设
    void applyDifficulty(Difficulty diff) {
        difficulty = diff;
        switch (diff) {
            case Difficulty::Easy:
                baseDropInterval = 1200;
                minDropInterval = 200;
                speedDecreasePerLevel = 60;
                linesPerLevel = 15;
                break;
            case Difficulty::Normal:
                baseDropInterval = 1000;
                minDropInterval = 100;
                speedDecreasePerLevel = 80;
                linesPerLevel = 10;
                break;
            case Difficulty::Hard:
                baseDropInterval = 800;
                minDropInterval = 80;
                speedDecreasePerLevel = 100;
                linesPerLevel = 8;
                break;
            case Difficulty::Expert:
                baseDropInterval = 600;
                minDropInterval = 50;
                speedDecreasePerLevel = 120;
                linesPerLevel = 5;
                break;
        }
    }
    
    const char* getDifficultyName() const {
        switch (difficulty) {
            case Difficulty::Easy:   return "EASY";
            case Difficulty::Normal: return "NORMAL";
            case Difficulty::Hard:   return "HARD";
            case Difficulty::Expert: return "EXPERT";
            default: return "UNKNOWN";
        }
    }
};

// 全局配置管理器
class ConfigManager {
public:
    static ConfigManager& getInstance() {
        static ConfigManager instance;
        return instance;
    }
    
    GameConfig& getConfig() { return config_; }
    const GameConfig& getConfig() const { return config_; }
    
    void setDifficulty(Difficulty diff) {
        config_.applyDifficulty(diff);
    }
    
    void nextDifficulty() {
        int next = (static_cast<int>(config_.difficulty) + 1) % 4;
        setDifficulty(static_cast<Difficulty>(next));
    }
    
    // 保存/加载配置（简化版本，实际可以用JSON等）
    bool saveConfig(const char* filename) {
        FILE* file = fopen(filename, "w");
        if (!file) return false;
        
        fprintf(file, "difficulty=%d\n", static_cast<int>(config_.difficulty));
        fprintf(file, "showGhostPiece=%d\n", config_.showGhostPiece ? 1 : 0);
        fprintf(file, "enableAnimations=%d\n", config_.enableAnimations ? 1 : 0);
        
        fclose(file);
        return true;
    }
    
    bool loadConfig(const char* filename) {
        FILE* file = fopen(filename, "r");
        if (!file) return false;
        
        char line[256];
        while (fgets(line, sizeof(line), file)) {
            int value;
            if (sscanf(line, "difficulty=%d", &value) == 1) {
                setDifficulty(static_cast<Difficulty>(value));
            } else if (sscanf(line, "showGhostPiece=%d", &value) == 1) {
                config_.showGhostPiece = (value != 0);
            } else if (sscanf(line, "enableAnimations=%d", &value) == 1) {
                config_.enableAnimations = (value != 0);
            }
        }
        
        fclose(file);
        return true;
    }

private:
    ConfigManager() {
        config_.applyDifficulty(Difficulty::Normal);
    }
    ConfigManager(const ConfigManager&) = delete;
    ConfigManager& operator=(const ConfigManager&) = delete;
    
    GameConfig config_;
};

// 便捷访问宏
#define CONFIG ConfigManager::getInstance().getConfig()

#endif // CONFIG_H
