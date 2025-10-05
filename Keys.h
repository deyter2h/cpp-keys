// main.cpp
// Compile: g++ main.cpp -o keyboard -lraylib -std=c++17

#include "raylib.h"
#include <vector>
#include <string>
#include <unordered_map>
#include <cmath>
#include <algorithm>

struct KeyRect {
    Rectangle rect;
    std::string label;
    int keyCode;
};

class KeyboardVisualizer {
public:
    KeyboardVisualizer(int screenW, int screenH)
        : screenW(screenW), screenH(screenH)
    {
        programStartMs = GetTime() * 1000.0;
        InitKeyMap();
        SetupLayout();
    }

    void Update() {
        double nowAbsMs = GetTime() * 1000.0;
        double nowMs = nowAbsMs - programStartMs;
        float dt = GetFrameTime();

        for (const KeyRect& k : keys) {
            int code = k.keyCode;
            if (code < 0) continue;

            bool down = IsKeyDown(code);
            bool wasDown = prevDown[code];

            if (down && !wasDown) {
                holdStartMs[code] = nowMs;
                hitTimeMs[code] = nowMs;
                hitExpireMs[code] = nowMs + 500.0;
                prevDown[code] = true;
                keyHitAlpha[code] = 1.0f;
            }
            else if (!down && wasDown) {
                prevDown[code] = false;
                holdStartMs.erase(code);
            }

            float targetPress = down ? 1.0f : 0.0f;
            float& pressA = keyPressAlpha[code];
            const float pressSpeed = 8.0f;
            pressA += (targetPress - pressA) * std::min(1.0f, pressSpeed * dt);

            float targetHit = 0.0f;
            if (hitExpireMs.count(code) && nowMs <= hitExpireMs[code]) targetHit = 1.0f;
            float& hitA = keyHitAlpha[code];
            const float hitSpeed = 6.0f;
            hitA += (targetHit - hitA) * std::min(1.0f, hitSpeed * dt);

            if (hitA < 0.001f) {
                keyHitAlpha.erase(code);
                hitTimeMs.erase(code);
                hitExpireMs.erase(code);
            }
            if (pressA < 0.001f) keyPressAlpha.erase(code);
        }
    }

    void Draw() {
        DrawRectangle(0, kbTop - 18, screenW, kbHeight + 36, Fade(BLACK, 0.08f));
        for (const KeyRect& k : keys) {
            bool isDown = (k.keyCode >= 0) ? IsKeyDown(k.keyCode) : false;
            float pressA = keyPressAlpha.count(k.keyCode) ? keyPressAlpha[k.keyCode] : 0.0f;
            DrawKey(k.rect, k.label, isDown, pressA);
            DrawKeyTimers(k);
        }
    }

private:
    int screenW, screenH;
    std::vector<KeyRect> keys;
    std::unordered_map<std::string, int> labelToKey;
    std::unordered_map<int, double> holdStartMs;
    std::unordered_map<int, double> hitTimeMs;
    std::unordered_map<int, double> hitExpireMs;
    std::unordered_map<int, bool> prevDown;
    std::unordered_map<int, float> keyPressAlpha;
    std::unordered_map<int, float> keyHitAlpha;
    double programStartMs = 0.0;
    float keyW = 86.0f;
    float keyH = 86.0f;
    float gap = 10.0f;
    float kbLeft = 0.0f;
    float kbTop = 0.0f;
    float kbHeight = 0.0f;
    float kbWidth = 0.0f; // <-- ширина всей раскладки (дл€ градиента)
    Color keyColor = Color{ 240,240,240,255 };
    Color keyBorder = Color{ 160,160,160,255 };
    Color keyShadow = Color{ 210,210,210,255 };
    Color labelColor = Color{ 30,30,30,255 };
    float roundness = 0.18f;

    // градиентные цвета (м€гкие, светлые)
    Color leftKeyColor = Color{ 190, 245, 200, 255 }; // м€гкий светло-зелЄный
    Color rightKeyColor = Color{ 255, 200, 200, 255 }; // м€гкий светло-красный

    void InitKeyMap() {
        for (char c = 'A'; c <= 'Z'; ++c) {
            std::string s(1, c);
            labelToKey[s] = KEY_A + (c - 'A');
        }
        labelToKey["1"] = KEY_ONE;
        labelToKey["2"] = KEY_TWO;
        labelToKey["3"] = KEY_THREE;
        labelToKey["4"] = KEY_FOUR;
        labelToKey["5"] = KEY_FIVE;
        labelToKey["6"] = KEY_SIX;
        labelToKey["7"] = KEY_SEVEN;
        labelToKey["8"] = KEY_EIGHT;
        labelToKey["9"] = KEY_NINE;
        labelToKey["0"] = KEY_ZERO;
        labelToKey["-"] = KEY_MINUS;
        labelToKey["="] = KEY_EQUAL;
        labelToKey["["] = KEY_LEFT_BRACKET;
        labelToKey["]"] = KEY_RIGHT_BRACKET;
        labelToKey[";"] = KEY_SEMICOLON;
        labelToKey["'"] = KEY_APOSTROPHE;
        labelToKey[","] = KEY_COMMA;
        labelToKey["."] = KEY_PERIOD;
        labelToKey["/"] = KEY_SLASH;
    }

    void SetupLayout() {
        float numberRowKeys = 12.0f;
        float numberRowWidth = numberRowKeys * keyW + (numberRowKeys - 1) * gap;
        float totalWidth = numberRowWidth;
        kbLeft = (screenW - totalWidth) * 0.5f;
        kbTop = screenH * 0.55f;
        kbHeight = keyH * 4 + gap * 3 + 40;
        kbWidth = totalWidth; // сохран€ем ширину раскладки дл€ градиента

        float offsetRow0 = 0.0f;
        float offsetRow1 = keyW * 0.5f + gap * 0.5f;
        float offsetRow2 = keyW * 0.88f + gap * 0.5f;
        float offsetRow3 = keyW * 1.64f + gap * 0.5f;
        float y0 = kbTop;
        float y1 = y0 + (keyH + gap);
        float y2 = y1 + (keyH + gap);
        float y3 = y2 + (keyH + gap);
        std::vector<std::string> row0 = { "1","2","3","4","5","6","7","8","9","0","-","=" };
        std::vector<std::string> row1 = { "Q","W","E","R","T","Y","U","I","O","P","[","]" };
        std::vector<std::string> row2 = { "A","S","D","F","G","H","J","K","L",";", "'" };
        std::vector<std::string> row3 = { "Z","X","C","V","B","N","M",",",".","/" };
        for (size_t i = 0; i < row0.size(); ++i) AddKey(kbLeft + offsetRow0 + i * (keyW + gap), y0, keyW, keyH, row0[i]);
        for (size_t i = 0; i < row1.size(); ++i) AddKey(kbLeft + offsetRow1 + i * (keyW + gap), y1, keyW, keyH, row1[i]);
        for (size_t i = 0; i < row2.size(); ++i) AddKey(kbLeft + offsetRow2 + i * (keyW + gap), y2, keyW, keyH, row2[i]);
        for (size_t i = 0; i < row3.size(); ++i) AddKey(kbLeft + offsetRow3 + i * (keyW + gap), y3, keyW, keyH, row3[i]);
    }

    void AddKey(float x, float y, float w, float h, const std::string& label) {
        KeyRect kr;
        kr.rect = Rectangle{ x, y, w, h };
        kr.label = label;
        kr.keyCode = KeyFromLabel(label);
        keys.push_back(kr);
    }

    int KeyFromLabel(const std::string& lbl) const {
        auto it = labelToKey.find(lbl);
        if (it != labelToKey.end()) return it->second;
        return -1;
    }

    // вспомог: линейна€ интерпол€ци€ цветов
    Color LerpColor(const Color& a, const Color& b, float t) const {
        t = std::max(0.0f, std::min(1.0f, t));
        Color out;
        out.r = (unsigned char)std::round(a.r + (b.r - a.r) * t);
        out.g = (unsigned char)std::round(a.g + (b.g - a.g) * t);
        out.b = (unsigned char)std::round(a.b + (b.b - a.b) * t);
        out.a = (unsigned char)std::round(a.a + (b.a - a.a) * t);
        return out;
    }

    void DrawKey(const Rectangle& r, const std::string& label, bool pressed, float pressA) const {
        // --- √радиент цвета клавиши ---
        float denom = std::max(1.0f, kbWidth - r.width);
        float t = (r.x - kbLeft) / denom;
        t = std::max(0.0f, std::min(1.0f, t));
        Color fillBase = LerpColor(leftKeyColor, rightKeyColor, t);
        Color fillPressed = Color{
            (unsigned char)std::max(0, (int)fillBase.r - 30),
            (unsigned char)std::max(0, (int)fillBase.g - 30),
            (unsigned char)std::max(0, (int)fillBase.b - 30),
            fillBase.a
        };
        Color fill = Color{
            (unsigned char)(fillBase.r + (fillPressed.r - fillBase.r) * pressA),
            (unsigned char)(fillBase.g + (fillPressed.g - fillBase.g) * pressA),
            (unsigned char)(fillBase.b + (fillPressed.b - fillBase.b) * pressA),
            255
        };

        // --- –исуем тень и основную клавишу ---
        float pushOffset = 6.0f * pressA;
        Rectangle shadowR = { r.x + 3, r.y + 6 + pushOffset * 0.5f, r.width, r.height };
        DrawRectangleRounded(shadowR, roundness, 8, ColorAlpha(keyShadow, 0.85f));
        DrawRectangleRounded(r, roundness, 8, keyBorder);
        Rectangle inner = { r.x + 2, r.y + 2 + pushOffset, r.width - 4, r.height - 4 };
        DrawRectangleRounded(inner, roundness, 8, fill);

        // --- ¬ерхн€€ полоса дл€ объема ---
        Rectangle topBand = { inner.x + 4, inner.y + 4, inner.width - 8, inner.height * 0.28f };
        DrawRectangleRounded(topBand, roundness * 0.8f, 8, ColorAlpha(WHITE, pressed ? 0.08f + 0.12f * pressA : 0.20f));
        if (pressA > 0.01f) {
            Rectangle pressedInner = { inner.x + 4, inner.y + 6, inner.width - 8, inner.height - 10 };
            DrawRectangleRounded(pressedInner, roundness * 0.9f, 8, ColorAlpha(BLACK, 0.04f * pressA));
        }

        // --- ќсновна€ надпись клавиши ---
        int fontSize = (int)std::round(r.height * 0.40f);
        int textW = MeasureText(label.c_str(), fontSize);
        float tx = r.x + (r.width - textW) * 0.5f;
        float ty = r.y + (r.height - fontSize) * 0.48f + pushOffset;
        DrawText(label.c_str(), (int)tx, (int)ty, fontSize, labelColor);

        // --- ƒоп. буква в левом нижнем углу ---
        std::string rowLetter;
        Color rowColor;
        if (r.y == kbTop) { rowLetter = "V"; rowColor = BLUE; }       // первый р€д
        else if (r.y == kbTop + (keyH + gap)) { rowLetter = "E"; rowColor = PURPLE; } // второй р€д
        else if (r.y == kbTop + 2 * (keyH + gap)) { rowLetter = "G"; rowColor = RED; }  // третий р€д
        else if (r.y == kbTop + 3 * (keyH + gap)) { rowLetter = "D"; rowColor = GRAY; } // четвертый р€д

        int rfs = 12; // размер шрифта дл€ буквы в левом нижнем углу
        DrawText(rowLetter.c_str(), (int)(r.x + 4), (int)(r.y + r.height - rfs - 4), rfs, rowColor);
    }

    void DrawKeyTimers(const KeyRect& k) {
        int code = k.keyCode;
        if (code < 0) return;
        double nowMs = GetTime() * 1000.0 - programStartMs;

        if (hitTimeMs.count(code)) {
            double hitVal = hitTimeMs[code];
            float alpha = keyHitAlpha.count(code) ? keyHitAlpha.at(code) : 0.0f;
            if (alpha > 0.001f) {
                std::string hitText = std::to_string((long long)std::llround(hitVal)) + " ms";
                int fs = 18;
                int w = MeasureText(hitText.c_str(), fs);
                float x = k.rect.x + (k.rect.width - w) * 0.5f;
                float y = k.rect.y - 20.0f;
                Color col = Color{ 255,200,50, (unsigned char)std::round(255.0f * alpha) };
                DrawText(hitText.c_str(), (int)x, (int)y, fs, col);

                // draw subtle yellow highlight behind the hit text (fades with alpha)
                Rectangle hl = { x - 6.0f, y - 4.0f, (float)w + 12.0f, (float)fs + 8.0f };
                Color hlCol = Color{ 255,210,80, (unsigned char)std::round(160.0f * alpha) };
                DrawRectangleRounded(hl, 0.12f, 6, hlCol);
                // redraw text on top to ensure readability
                DrawText(hitText.c_str(), (int)x, (int)y, fs, col);
            }
        }

        if (holdStartMs.count(code)) {
            double heldFor = nowMs - holdStartMs[code];
            if (heldFor < 0) heldFor = 0;
            std::string holdText = std::to_string((long long)std::llround(heldFor)) + " ms";
            int fs = 18;
            int w = MeasureText(holdText.c_str(), fs);
            float x = k.rect.x + k.rect.width - w - 6;
            float y = k.rect.y + k.rect.height - fs - 6;
            float alpha = keyPressAlpha.count(code) ? keyPressAlpha.at(code) : 0.0f;
            Color c = Color{ 80,80,80, (unsigned char)std::round(255.0f * alpha) };
            DrawText(holdText.c_str(), (int)x, (int)y, fs, c);
        }
    }
};
