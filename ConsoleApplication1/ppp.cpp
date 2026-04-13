//#include <SFML/Graphics.hpp>
//#include <iostream>
//#include <vector>
//#include <sstream>
//#include <string>
//#include <fstream>
//#include <SFML/Audio.hpp>
//#include <iomanip>
//using namespace std;
//using namespace sf;
//
//// ============================================================
////  Struct الكرة النارية
//// ============================================================
//struct Fireball {
//    Sprite sprite;
//    Vector2f velocity;
//    bool active = false;
//};
//
//// ============================================================
////  Enum حالة اللعبة
//// ============================================================
//enum class GameState {
//    MENU,
//    PLAYING,
//    SETTINGS
//};
//
//// ============================================================
////  MenuItem — زرار في القائمة
//// ============================================================
//struct MenuItem {
//    RectangleShape box;
//    string         label;
//    Color          normalColor = Color(30, 30, 60);
//    Color          hoverColor = Color(80, 140, 255);
//    Color          borderNormal = Color(80, 80, 140);
//    Color          borderHover = Color(150, 200, 255);
//    bool           hovered = false;
//
//    MenuItem(const string& lbl, float x, float y, float w = 300.f, float h = 60.f) {
//        label = lbl;
//        box.setSize({ w, h });
//        box.setPosition(x, y);
//        box.setFillColor(normalColor);
//        box.setOutlineThickness(2.f);
//        box.setOutlineColor(borderNormal);
//    }
//
//    // تحقق هل الماوس فوقه
//    bool checkHover(Vector2i mousePos) {
//        FloatRect bounds = box.getGlobalBounds();
//        hovered = bounds.contains((float)mousePos.x, (float)mousePos.y);
//        if (hovered) {
//            box.setFillColor(hoverColor);
//            box.setOutlineColor(borderHover);
//        }
//        else {
//            box.setFillColor(normalColor);
//            box.setOutlineColor(borderNormal);
//        }
//        return hovered;
//    }
//};
//
//// ============================================================
////  رسم نص بدون font خارجي — بنرسم حروف بـ rectangles
////  (بسيطة ومضمونة تشتغل بدون ملفات)
//// ============================================================
//
//// بديل بسيط: نرسم الكلمة كـ RectangleShapes صغيرة
//// كل حرف بيتمثل بـ pixel pattern 5×7
//// ملاحظة: لو عندك font.ttf، استخدم sf::Text بدل ده
//
//// لأن SFML بيحتاج font file لـ sf::Text،
//// هنستخدم حيلة: نرسم كل حرف يدوياً بـ pixel rects
//
//struct PixelText {
//    vector<RectangleShape> pixels;
//
//    // pixel font 5x7 للحروف الإنجليزية الكبيرة + بعض الصغيرة
//    // كل حرف: array من 7 rows × 5 cols (0=فاضي، 1=مليان)
//    static const int CHAR_W = 5;
//    static const int CHAR_H = 7;
//
//    // بنعرف الحروف اللي محتاجينها فقط
//    // P L A Y S E T I N G X (للقائمة)
//    static vector<vector<int>> getChar(char c) {
//        switch (toupper(c)) {
//        case 'P': return { {1,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,0},{1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0} };
//        case 'L': return { {1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0},{1,1,1,1,1} };
//        case 'A': return { {0,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1} };
//        case 'Y': return { {1,0,0,0,1},{1,0,0,0,1},{0,1,0,1,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0} };
//        case 'S': return { {0,1,1,1,1},{1,0,0,0,0},{1,0,0,0,0},{0,1,1,1,0},{0,0,0,0,1},{0,0,0,0,1},{1,1,1,1,0} };
//        case 'E': return { {1,1,1,1,1},{1,0,0,0,0},{1,0,0,0,0},{1,1,1,1,0},{1,0,0,0,0},{1,0,0,0,0},{1,1,1,1,1} };
//        case 'T': return { {1,1,1,1,1},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0} };
//        case 'I': return { {1,1,1,1,1},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{1,1,1,1,1} };
//        case 'N': return { {1,0,0,0,1},{1,1,0,0,1},{1,0,1,0,1},{1,0,0,1,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1} };
//        case 'G': return { {0,1,1,1,0},{1,0,0,0,1},{1,0,0,0,0},{1,0,1,1,1},{1,0,0,0,1},{1,0,0,0,1},{0,1,1,1,0} };
//        case 'X': return { {1,0,0,0,1},{0,1,0,1,0},{0,0,1,0,0},{0,0,1,0,0},{0,1,0,1,0},{1,0,0,0,1},{1,0,0,0,1} };
//        case 'O': return { {0,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{0,1,1,1,0} };
//        case 'K': return { {1,0,0,1,0},{1,0,1,0,0},{1,1,0,0,0},{1,1,0,0,0},{1,0,1,0,0},{1,0,0,1,0},{1,0,0,0,1} };
//        case 'B': return { {1,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,0} };
//        case 'C': return { {0,1,1,1,0},{1,0,0,0,1},{1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,1},{0,1,1,1,0} };
//        case 'D': return { {1,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,0} };
//        case 'F': return { {1,1,1,1,1},{1,0,0,0,0},{1,0,0,0,0},{1,1,1,1,0},{1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0} };
//        case 'H': return { {1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1} };
//        case 'M': return { {1,0,0,0,1},{1,1,0,1,1},{1,0,1,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1} };
//        case 'R': return { {1,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,0},{1,0,1,0,0},{1,0,0,1,0},{1,0,0,0,1} };
//        case 'U': return { {1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{0,1,1,1,0} };
//        case 'V': return { {1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{0,1,0,1,0},{0,1,0,1,0},{0,0,1,0,0} };
//        case 'W': return { {1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,1,0,1},{1,0,1,0,1},{1,1,0,1,1},{1,0,0,0,1} };
//        case 'Z': return { {1,1,1,1,1},{0,0,0,1,0},{0,0,1,0,0},{0,1,0,0,0},{1,0,0,0,0},{1,0,0,0,0},{1,1,1,1,1} };
//        case ' ': return { {0,0,0,0,0},{0,0,0,0,0},{0,0,0,0,0},{0,0,0,0,0},{0,0,0,0,0},{0,0,0,0,0},{0,0,0,0,0} };
//        default:  return { {0,0,0,0,0},{0,0,0,0,0},{0,0,0,0,0},{1,1,1,1,1},{0,0,0,0,0},{0,0,0,0,0},{0,0,0,0,0} };
//        }
//    }
//
//    void build(const string& text, float startX, float startY,
//        float pixSize, Color col)
//    {
//        pixels.clear();
//        float cx = startX;
//        for (char c : text) {
//            auto pattern = getChar(c);
//            for (int row = 0; row < CHAR_H; row++) {
//                for (int col2 = 0; col2 < CHAR_W; col2++) {
//                    if (pattern[row][col2]) {
//                        RectangleShape pix({ pixSize, pixSize });
//                        pix.setFillColor(col);
//                        pix.setPosition(cx + col2 * pixSize,
//                            startY + row * pixSize);
//                        pixels.push_back(pix);
//                    }
//                }
//            }
//            cx += (CHAR_W + 1) * pixSize; // مسافة بين الحروف
//        }
//    }
//
//    void draw(RenderWindow& win) {
//        for (auto& p : pixels) win.draw(p);
//    }
//};
//
//int main()
//{
//    Vector2f l(1387.f, 768.f);
//    RenderWindow window(VideoMode(l.x, l.y), "goko and seven balls");
//    window.setFramerateLimit(60);
//    window.setKeyRepeatEnabled(false);
//
//    // --------------------------------------------------------
//    //  الموسيقى
//    // --------------------------------------------------------
//    Music backgroundMusic;
//    backgroundMusic.openFromFile("September_Balcony.MP3");
//    backgroundMusic.setLoop(true);
//    backgroundMusic.setVolume(100.f);
//    backgroundMusic.play();
//
//    // --------------------------------------------------------
//    //  حالة اللعبة
//    // --------------------------------------------------------
//    GameState state = GameState::MENU;
//
//    // --------------------------------------------------------
//    //  القائمة الرئيسية
//    // --------------------------------------------------------
//    float menuCenterX = l.x / 2.f - 150.f; // وسط الشاشة (عرض الزرار 300)
//
//    MenuItem btnPlay("PLAY", menuCenterX, 280.f);
//    MenuItem btnSettings("SETTINGS", menuCenterX, 370.f);
//    MenuItem btnExit("EXIT", menuCenterX, 460.f);
//
//    // عنوان اللعبة
//    PixelText titleText;
//    titleText.build("GOKO", l.x / 2.f - 160.f, 120.f, 12.f, Color(255, 200, 50));
//
//    // نصوص الأزرار (pixel font)
//    PixelText txtPlay, txtSettings, txtExit;
//    txtPlay.build("PLAY", menuCenterX + 90.f, 299.f, 6.f, Color(255, 255, 255));
//    txtSettings.build("SETTINGS", menuCenterX + 50.f, 389.f, 6.f, Color(255, 255, 255));
//    txtExit.build("EXIT", menuCenterX + 100.f, 479.f, 6.f, Color(255, 255, 255));
//
//    // خلفية القائمة
//    RectangleShape menuBg({ l.x, l.y });
//    menuBg.setFillColor(Color(10, 10, 25));
//
//    // نجوم خلفية
//    vector<CircleShape> stars;
//    srand(42);
//    for (int i = 0; i < 120; i++) {
//        CircleShape s(rand() % 2 + 1.f);
//        s.setFillColor(Color(200, 200, 255, rand() % 180 + 60));
//        s.setPosition(rand() % (int)l.x, rand() % (int)l.y);
//        stars.push_back(s);
//    }
//
//    // خط فاصل تحت العنوان
//    RectangleShape titleLine({ 400.f, 3.f });
//    titleLine.setFillColor(Color(80, 140, 255, 180));
//    titleLine.setPosition(l.x / 2.f - 200.f, 230.f);
//
//    // إطار القائمة
//    RectangleShape menuFrame({ 380.f, 280.f });
//    menuFrame.setFillColor(Color(20, 20, 45, 220));
//    menuFrame.setOutlineColor(Color(60, 80, 160));
//    menuFrame.setOutlineThickness(2.f);
//    menuFrame.setPosition(menuCenterX - 40.f, 255.f);
//
//    // سهم hover
//    RectangleShape arrow({ 20.f, 4.f });
//    arrow.setFillColor(Color(150, 200, 255));
//
//    // --------------------------------------------------------
//    //  شاشة Settings
//    // --------------------------------------------------------
//    PixelText txtSettingsTitle, txtBack, txtVol;
//    txtSettingsTitle.build("SETTINGS", l.x / 2.f - 130.f, 150.f, 8.f, Color(255, 200, 50));
//    txtVol.build("VOLUME: ON", l.x / 2.f - 130.f, 300.f, 5.f, Color(180, 220, 255));
//    txtBack.build("BACK", l.x / 2.f - 60.f, 500.f, 6.f, Color(255, 255, 255));
//    MenuItem btnBack("BACK", l.x / 2.f - 150.f, 485.f);
//
//    // --------------------------------------------------------
//    //  الخلفية (للعبة)
//    // --------------------------------------------------------
//    Texture background;
//    background.loadFromFile("Gemini_Generated_Image_6gypz6gypz6gypz6.PNG");
//    Sprite sprt;
//    sprt.setTexture(background);
//    background.setRepeated(true);
//    sprt.setTextureRect(IntRect(0, 0, 10000, 10000));
//    sprt.setPosition(-2500, -2500);
//
//    // --------------------------------------------------------
//    //  شخصية اللاعب
//    // --------------------------------------------------------
//    sf::Texture home;
//    home.loadFromFile("toppng.com-walking-mario-sprite-2-by-matadusknui-on-deviantart-rpg-maker-vx-mario-sprites-724x503.PNG");
//    Sprite bo(home);
//    bo.setScale(3, 3);
//    bo.setTextureRect(IntRect(44, 2 * 62, 44, 62));
//    bo.setPosition(200, 200);
//    int x = 1;
//
//    // --------------------------------------------------------
//    //  النار
//    // --------------------------------------------------------
//    Texture fireTex;
//    bool fireTexLoaded = fireTex.loadFromFile("fireball.png");
//    const int POOL_SIZE = 500;
//    Fireball fireballs[POOL_SIZE];
//    CircleShape fireCircle(10.f);
//    fireCircle.setFillColor(Color(255, 100, 0));
//    if (fireTexLoaded) {
//        for (auto& f : fireballs) {
//            f.sprite.setTexture(fireTex);
//            f.sprite.setScale(0.05f, 0.05f);
//        }
//    }
//    Vector2f playerDir(0.f, 1.f);
//
//    // --------------------------------------------------------
//    //  Game Loop
//    // --------------------------------------------------------
//    while (window.isOpen())
//    {
//        Vector2i mousePos = Mouse::getPosition(window);
//
//        // --- Events ---
//        Event event;
//        while (window.pollEvent(event))
//        {
//            if (event.type == Event::Closed)
//                window.close();
//
//            // ---- كليك الماوس ----
//            if (event.type == Event::MouseButtonPressed &&
//                event.mouseButton.button == Mouse::Left)
//            {
//                if (state == GameState::MENU) {
//                    if (btnPlay.hovered)     state = GameState::PLAYING;
//                    if (btnSettings.hovered) state = GameState::SETTINGS;
//                    if (btnExit.hovered)     window.close();
//                }
//                else if (state == GameState::SETTINGS) {
//                    if (btnBack.hovered) state = GameState::MENU;
//                }
//            }
//
//            // ESC ترجع للقائمة
//            if (event.type == Event::KeyPressed &&
//                event.key.code == Keyboard::Escape) {
//                if (state == GameState::PLAYING ||
//                    state == GameState::SETTINGS)
//                    state = GameState::MENU;
//            }
//        }
//
//        // ============================================================
//        //  UPDATE
//        // ============================================================
//
//        if (state == GameState::MENU)
//        {
//            // تحديث الـ hover
//            btnPlay.checkHover(mousePos);
//            btnSettings.checkHover(mousePos);
//            btnExit.checkHover(mousePos);
//
//            // لون نص الأزرار يتغير مع الـ hover
//            Color cPlay = btnPlay.hovered ? Color(10, 10, 40) : Color(255, 255, 255);
//            Color cSettings = btnSettings.hovered ? Color(10, 10, 40) : Color(255, 255, 255);
//            Color cExit = btnExit.hovered ? Color(10, 10, 40) : Color(255, 255, 255);
//
//            txtPlay.build("PLAY", menuCenterX + 90.f, 299.f, 6.f, cPlay);
//            txtSettings.build("SETTINGS", menuCenterX + 50.f, 389.f, 6.f, cSettings);
//            txtExit.build("EXIT", menuCenterX + 100.f, 479.f, 6.f, cExit);
//        }
//        else if (state == GameState::SETTINGS)
//        {
//            btnBack.checkHover(mousePos);
//            Color cBack = btnBack.hovered ? Color(10, 10, 40) : Color(255, 255, 255);
//            txtBack.build("BACK", l.x / 2.f - 60.f, 500.f, 6.f, cBack);
//        }
//        else if (state == GameState::PLAYING)
//        {
//            // حركة اللاعب
//            if (Keyboard::isKeyPressed(Keyboard::Right))
//            {
//                bo.move(5.f, 0.f);
//                playerDir = { 1.f, 0.f };
//                x++; x %= 6;
//                bo.setTextureRect(IntRect(x * 44, 2 * 62, 44, 62));
//            }
//            if (Keyboard::isKeyPressed(Keyboard::Left))
//            {
//                bo.move(-5.f, 0.f);
//                playerDir = { -1.f, 0.f };
//                x++; x %= 6;
//                bo.setTextureRect(IntRect(x * 44, 62, 44, 62));
//            }
//            if (Keyboard::isKeyPressed(Keyboard::Up))
//            {
//                bo.move(0.f, -5.f);
//                playerDir = { 0.f, -1.f };
//                x++; x %= 6;
//                bo.setTextureRect(IntRect(x * 44, 3 * 62, 44, 62));
//            }
//            if (Keyboard::isKeyPressed(Keyboard::Down))
//            {
//                bo.move(0.f, 5.f);
//                playerDir = { 0.f, 1.f };
//                x++; x %= 6;
//                bo.setTextureRect(IntRect(x * 44, 0 * 62, 44, 62));
//            }
//
//            // إطلاق النار
//            if (Keyboard::isKeyPressed(Keyboard::Space))
//            {
//                for (auto& f : fireballs)
//                {
//                    if (!f.active)
//                    {
//                        f.active = true;
//                        f.velocity = playerDir * 15.f;
//                        f.sprite.setPosition(bo.getPosition().x + 66.f,
//                            bo.getPosition().y + 93.f);
//                        break;
//                    }
//                }
//            }
//
//            // تحديث النار
//            for (auto& f : fireballs)
//            {
//                if (!f.active) continue;
//                f.sprite.move(f.velocity);
//                Vector2f pos = f.sprite.getPosition();
//                if (pos.x < -200 || pos.x > 3000 ||
//                    pos.y < -200 || pos.y > 3000)
//                    f.active = false;
//            }
//        }
//
//        // ============================================================
//        //  DRAW
//        // ============================================================
//        window.clear();
//
//        // ---- القائمة ----
//        if (state == GameState::MENU)
//        {
//            window.draw(menuBg);
//            for (auto& s : stars) window.draw(s);
//
//            window.draw(titleLine);
//            window.draw(menuFrame);
//
//            window.draw(btnPlay.box);
//            window.draw(btnSettings.box);
//            window.draw(btnExit.box);
//
//            // سهم بجانب الزرار المحدد
//            if (btnPlay.hovered) {
//                arrow.setPosition(menuCenterX - 30.f, 306.f);
//                window.draw(arrow);
//            }
//            if (btnSettings.hovered) {
//                arrow.setPosition(menuCenterX - 30.f, 396.f);
//                window.draw(arrow);
//            }
//            if (btnExit.hovered) {
//                arrow.setPosition(menuCenterX - 30.f, 486.f);
//                window.draw(arrow);
//            }
//
//            titleText.draw(window);
//            txtPlay.draw(window);
//            txtSettings.draw(window);
//            txtExit.draw(window);
//        }
//
//        // ---- Settings ----
//        else if (state == GameState::SETTINGS)
//        {
//            window.draw(menuBg);
//            for (auto& s : stars) window.draw(s);
//            window.draw(btnBack.box);
//            txtSettingsTitle.draw(window);
//            txtVol.draw(window);
//            txtBack.draw(window);
//        }
//
//        // ---- اللعبة ----
//        else if (state == GameState::PLAYING)
//        {
//            window.draw(sprt);
//            window.draw(bo);
//
//            for (auto& f : fireballs)
//            {
//                if (!f.active) continue;
//                if (fireTexLoaded)
//                    window.draw(f.sprite);
//                else {
//                    fireCircle.setPosition(f.sprite.getPosition());
//                    window.draw(fireCircle);
//                }
//            }
//        }
//
//        window.display();
//    }
//
//    return 0;
//}