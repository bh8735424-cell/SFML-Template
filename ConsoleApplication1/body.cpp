#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <vector>
#include <cmath>
using namespace std;
using namespace sf;

RenderWindow window;
View view;
Texture dfr, poy, backgroundTex, homeTex;
Sprite sprt, bo;
RectangleShape fort(Vector2f(600, 100));
Music backgroundMusic;
CircleShape circ(25,4);



int r = 1;      // اتجاه شكل الطلقة
int h = 1;      // اتجاه حركة الطلقة (يمين، يسار، إلخ)
int x = 0;      // عداد فريمات التحريك (Animation)
bool e = 1;     // متغير حالة (يمكن استخدامه للقوائم لاحقاً)

// =========================================================
// 2. الهياكل البرمجية (Structs)
// =========================================================

// هيكل الرصاصة (Bullet)
struct non {
    Sprite o;
    Vector2f velo;

    non(Vector2f posi, Vector2f v, Texture& tec) {
        o.setTexture(tec);
        o.setScale(.25, .25);

        // تحديد الجزء المطلوب من صورة الرصاصة بناءً على اتجاه اللاعب
        if (r == 1)      o.setTextureRect(IntRect(0, 0, 417, 311));      // يمين
        else if (r == 2) o.setTextureRect(IntRect(417, 0, 417, 311));    // يسار
        else if (r == 3) o.setTextureRect(IntRect(3 * 417, 0, 417, 311)); // أسفل
        else if (r == 4) o.setTextureRect(IntRect(2 * 417, 0, 417, 311)); // أعلى

        o.setPosition(posi);
        velo = v;
    }
};

// هيكل الزومبي (Zombie)
struct zom {
    float spead;
    Sprite zompi;
    int hel;

    zom(Vector2f opo, Texture& zoo) {
        zompi.setPosition(opo);
        zompi.setTexture(zoo);
        zompi.setScale(.25, .25);
        spead = 1;      // سرعة مطاردة الزومبي
        hel = 5;        // عدد الطلقات لقتل الزومبي
    }
};

// حاويات لتخزين كائنات اللعبة
vector<zom> body;
vector<non> jac;

// =========================================================
// 3. الدوال الأساسية (Core Functions)
// =========================================================

// دالة البداية: لتحميل الملفات وإعداد العناصر لأول مرة
void start() {
    // إنشاء النافذة
    window.create(VideoMode(1387, 768), "Goku and Seven Balls");
    window.setFramerateLimit(40);
    circ.setOrigin(circ.getLocalBounds().width / 2, circ.getLocalBounds().height / 2);

    // تحميل الصور من الملفات
    dfr.loadFromFile("zompi.PNG");
    poy.loadFromFile("kolo.PNG");
    backgroundTex.loadFromFile("Gemini_Generated_Image_6gypz6gypz6gypz6.PNG");
    homeTex.loadFromFile("Gemini_Generated_Image_ykuwcuykuwcuykuw-removebg-preview.PNG");

    // إنشاء 10 زومبي في مواقع مختلفة
    for (int c = 0; c < 10; c++) {
        body.push_back(zom(Vector2f(50 * (c * 10), 50 * (c *10)), dfr));
    }

    // إعداد الجدار (Fort)
    fort.setPosition(20, 800);
    fort.setFillColor(Color::Red);

    // إعداد الخلفية (Background)
    sprt.setTexture(backgroundTex);
    backgroundTex.setRepeated(true);
    sprt.setTextureRect(IntRect(0, 0, 10000, 10000));
    sprt.setPosition(-2500, -2500);

    // إعداد اللاعب (Player - Goku)
    bo.setTexture(homeTex);
    bo.setScale(2, 2);
    bo.setTextureRect(IntRect(60.5, 2 * 85.5, 60.5, 85.5)); // الفريم الابتدائي
    bo.setPosition(200, 200);

    // إعداد الكاميرا (View)
    view.setSize(500, 200);

    // إعداد الموسيقى
    if (backgroundMusic.openFromFile("September_Balcony.MP3")) {
        backgroundMusic.setLoop(true);
        backgroundMusic.play();
    }
}

// دالة التحديث: لمعالجة المنطق والحركة والتصادم
void ubdate() {
    Vector2i moPs = Mouse::getPosition(window);
    Vector2f mw = window.mapPixelToCoords(moPs);
    circ.setPosition(mw);
    Vector2f prev = bo.getPosition(); // تخزين الموقع قبل الحركة (للجدار)

    // 1. منطق مطاردة الزومبي للاعب
    for (auto& q : body) {
        Vector2f direction = (bo.getPosition() - q.zompi.getPosition());
        float len = sqrt(direction.x * direction.x + direction.y * direction.y);
        if (len != 0) {
            q.zompi.move((direction.x / len) * q.spead, (direction.y / len) * q.spead);
        }
    }

    // 2. معالجة الأحداث (Events) مثل إغلاق النافذة والضرب
    Event event;
    while (window.pollEvent(event)) {
        if (event.type == Event::Closed)
            window.close();

        // إطلاق الرصاص عند ضغط المسافة (Space)
        if (event.type == Event::KeyPressed && event.key.code == Keyboard::Space) {
            Vector2f loka(bo.getPosition().x +30, bo.getPosition().y +20 );
            Vector2f ty(0.f, 0.f);

            if (h == 1) ty = Vector2f(15, 0);   // يمين
            if (h == 2) ty = Vector2f(-15, 0);  // يسار
            if (h == 3) ty = Vector2f(0, 15);   // أسفل
            if (h == 4) ty = Vector2f(0, -15);  // أعلى

            jac.push_back(non(loka, ty, poy));
        }
    }

    // 3. مدخلات الحركة للاعب (Keyboard Input)
    if (Keyboard::isKeyPressed(Keyboard::Right)) {
        r = 1; h = 1; bo.move(5.f, 0.f);
        x = (x + 1) % 12; bo.setTextureRect(IntRect(x * 60.5, 2 * 85.5, 60.5, 85.5));
    }
    if (Keyboard::isKeyPressed(Keyboard::Left)) {
        r = 2; h = 2; bo.move(-5.f, 0.f);
        x = (x + 1) % 12; bo.setTextureRect(IntRect(x * 60.5, 85.5, 60.5, 85.5));
    }
    if (Keyboard::isKeyPressed(Keyboard::Up)) {
        r = 3; h = 4; bo.move(0.f, -5.f);
        x = (x + 1) % 12; bo.setTextureRect(IntRect(x * 60.5, 3 * 85.5, 60.5, 85.5));
    }
    if (Keyboard::isKeyPressed(Keyboard::Down)) {
        r = 4; h = 3; bo.move(0.f, 5.f);
        x = (x + 1) % 12; bo.setTextureRect(IntRect(x * 60.5, 0 * 85.5, 60.5, 85.5));
    }

    // 4. تصادم اللاعب مع الجدار
    if (bo.getGlobalBounds().intersects(fort.getGlobalBounds())) {
        bo.setPosition(prev);
    }

    // 5. تحريك الطلقات ومعالجة تصادمها مع الزومبي
    for (int i = 0; i < jac.size(); i++) {
        jac[i].o.move(jac[i].velo);

        bool bulletRemoved = false;
        for (int j = 0; j < body.size(); j++) {
            if (jac[i].o.getGlobalBounds().intersects(body[j].zompi.getGlobalBounds())) {
                body[j].hel--;      // إنقاص حياة الزومبي
                jac.erase(jac.begin() + i); // مسح الرصاصة
                i--;                // تعديل العداد بعد المسح
                bulletRemoved = true;
                break;
            }
        }
    }

    // 6. مسح الزومبي من الذاكرة إذا مات (صحتة <= 0)
    for (int i = 0; i < body.size(); i++) {
        if (body[i].hel <= 0) {
            body.erase(body.begin() + i);
            i--;
        }
    }

    // تحديث مركز الكاميرا ليلحق باللاعب
    view.setCenter(bo.getPosition().x + 100, bo.getPosition().y + 100);
}

// دالة الرسم: لعرض كل العناصر على الشاشة
void draw() {
    window.clear();

     //window.setView(view); // تفعيل الكاميرا المتحركة

    window.draw(sprt);    // رسم الخلفية
    window.draw(bo);      // رسم اللاعب
    window.draw(fort);    // رسم الجدار
    window.draw(circ);
    for (auto& z : body) window.draw(z.zompi); // رسم الزومبي
    for (auto& t : jac) window.draw(t.o);      // رسم الطلقات

    window.display();                    
}

// =========================================================
// 4. الدالة الرئيسية (Main)                                                                                   
// =========================================================
int main() {
    start(); // التشغيل مرة واحدة عند البداية

    // دورة اللعبة المستمرة
    while (window.isOpen()) {
        ubdate(); // تحديث الحسابات والمنطق
        draw();   // عرض النتائج
    }

    return 0;
}