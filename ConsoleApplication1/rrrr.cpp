////Texture goko;                                                             /////////////////////////دي بتظبط الصور تجيبها من علي الديسك وتحطها علي الرام   
// //goko.loadFromFile("Gemini_Generated_Image_dhj0modhj0modhj0-removebg-preview.PNG");//////////ثم تضعها في الاسبريت ليتم عرضها علي الشاشه
// //Sprite spr;                                                                     //////////
// //spr.setTexture(goko);                                                          /////////
// //spr.setScale(0.5f, 0.5f);                                                      //////// 
// //spr.setPosition(0.f, 0.f);//هنا بنقول اللاعب اقف عند ال0وال0
// //
// //     //CircleShape cir(80.f);
//    //cir.setPosition(200.f, 200.f);
//    //cir.setFillColor(Color::Blue);
//////ب 
////Texture menio;
////menio.loadFromFile("Gemini_Generated_Image_46rajw46rajw46ra.PNG");
////Sprite man;
////man.setTexture(menio);
////man.setScale(1, 1);
/// طن جوجو عشان اللاعب ييجي في النص      if (Keyboard::isKeyPressed(Keyboard::A))
//spr.move(-5.f, 0.f);
//if (Keyboard::isKeyPressed(Keyboard::D))
//spr.move(5.f, 0.f);
//if (Keyboard::isKeyPressed(Keyboard::W))
//spr.move(0.f, -5.f);
//if (Keyboard::isKeyPressed(Keyboard::S))
//spr.move(0.f, 5.f);
//if (Mouse::isButtonPressed(Mouse::Left))
//
//{
//    Vector2i mo = Mouse::getPosition(window);
//    spr.setPosition(mo.x, mo.y);
//}
//if (spr.getGlobalBounds().intersects(cir.getGlobalBounds()))
//{
//    cir.setPosition(l.x - cir.getPosition().x, l.y - cir.getPosition().y);
//    n += 1;
//    cout << n
// 
// 
// 
//#include <SFML/Graphics.hpp>
//#include <SFML/Audio.hpp>
//#include <vector>
//#include <iostream>
//using namespace sf;
//using namespace std;

//// ============================================================
////  Constants
//// ============================================================
//const float GRAVITY = 0.5f;
//const float JUMP_FORCE = -12.f;
//const float MOVE_SPEED = 5.f;
//const float BULLET_SPEED = 12.f;
//const int   SCREEN_W = 1200;
//const int   SCREEN_H = 600;
//
//// ============================================================
////  Bullet (X-Buster)
//// ============================================================
//struct Bullet {
//    RectangleShape shape;
//    Vector2f velocity;
//    bool active = false;
//    Bullet() {
//        shape.setSize({ 16.f, 8.f });
//        shape.setFillColor(Color(100, 220, 255));
//        shape.setOutlineColor(Color(200, 240, 255));
//        shape.setOutlineThickness(1.f);
//    }
//};
//
//// ============================================================
////  Enemy
//// ============================================================
//struct Enemy {
//    RectangleShape shape;
//    float speed = 1.5f;
//    int   health = 3;
//    bool  alive = true;
//    bool  facingLeft = true;
//    float patrolLeft, patrolRight;
//    // hit flash timer
//    float flashTimer = 0.f;
//
//    Enemy(float x, float y, float pLeft, float pRight) {
//        shape.setSize({ 40.f, 48.f });
//        shape.setFillColor(Color(220, 60, 60));
//        shape.setOutlineColor(Color(255, 120, 120));
//        shape.setOutlineThickness(1.5f);
//        shape.setPosition(x, y);
//        patrolLeft = pLeft;
//        patrolRight = pRight;
//    }
//
//    void update() {
//        if (!alive) return;
//        if (flashTimer > 0.f) {
//            flashTimer -= 1.f;
//            shape.setFillColor(flashTimer > 0.f ? Color(255, 255, 255) : Color(220, 60, 60));
//        }
//        float nx = shape.getPosition().x + (facingLeft ? -speed : speed);
//        if (nx < patrolLeft) { facingLeft = false; nx = patrolLeft; }
//        if (nx > patrolRight) { facingLeft = true;  nx = patrolRight; }
//        shape.setPosition(nx, shape.getPosition().y);
//    }
//};
//
//// ============================================================
////  Platform
//// ============================================================
//struct Platform {
//    RectangleShape shape;
//    Platform(float x, float y, float w, float h, Color c = Color(80, 160, 80)) {
//        shape.setSize({ w, h });
//        shape.setFillColor(c);
//        shape.setOutlineColor(Color(40, 100, 40));
//        shape.setOutlineThickness(1.5f);
//        shape.setPosition(x, y);
//    }
//};
//
//// ============================================================
////  Helper — AABB collision
//// ============================================================
//bool collides(const FloatRect& a, const FloatRect& b) {
//    return a.intersects(b);
//}
//
//// ============================================================
////  Main
//// ============================================================
//int main()
//{
//    RenderWindow window(VideoMode(SCREEN_W, SCREEN_H), "Mega Man X - SFML");
//    window.setFramerateLimit(60);
//
//    // ---- Player shape ----
//    RectangleShape player({ 36.f, 48.f });
//    player.setFillColor(Color(30, 120, 220));
//    player.setOutlineColor(Color(100, 180, 255));
//    player.setOutlineThickness(2.f);
//    player.setPosition(100.f, 400.f);
//
//    // Helmet highlight
//    RectangleShape helmet({ 36.f, 18.f });
//    helmet.setFillColor(Color(80, 160, 255));
//    helmet.setOutlineThickness(0);
//
//    Vector2f playerVel(0.f, 0.f);
//    bool onGround = false;
//    bool facingRight = true;
//    bool canDash = true;
//    bool isDashing = false;
//    float dashTimer = 0.f;
//    int   health = 8;
//    float invTimer = 0.f;   // invincibility frames after hit
//
//    // ---- X-Buster bullets ----
//    const int BPOOL = 8;
//    Bullet bullets[BPOOL];
//
//    // ---- Platforms ----
//    vector<Platform> platforms;
//    // Ground
//    platforms.emplace_back(0.f, 530.f, 1200.f, 70.f, Color(60, 140, 60));
//    // Floating platforms
//    platforms.emplace_back(200.f, 420.f, 160.f, 18.f);
//    platforms.emplace_back(440.f, 340.f, 160.f, 18.f);
//    platforms.emplace_back(680.f, 260.f, 160.f, 18.f);
//    platforms.emplace_back(880.f, 360.f, 160.f, 18.f);
//    platforms.emplace_back(600.f, 460.f, 120.f, 18.f);
//    platforms.emplace_back(50.f, 320.f, 120.f, 18.f);
//
//    // ---- Enemies ----
//    vector<Enemy> enemies;
//    enemies.emplace_back(250.f, 482.f, 210.f, 500.f);
//    enemies.emplace_back(500.f, 292.f, 450.f, 580.f);
//    enemies.emplace_back(700.f, 212.f, 690.f, 820.f);
//    enemies.emplace_back(900.f, 312.f, 870.f, 1020.f);
//
//    // ---- HUD ----
//    // health bar bg
//    RectangleShape hpBg({ 160.f, 18.f });
//    hpBg.setFillColor(Color(40, 40, 40));
//    hpBg.setPosition(20.f, 20.f);
//    RectangleShape hpBar({ 160.f, 18.f });
//    hpBar.setFillColor(Color(60, 200, 80));
//    hpBar.setPosition(20.f, 20.f);
//
//    // score / kills
//    int kills = 0;
//
//    // ---- Background ----
//    // Sky gradient layers (drawn as rects)
//    RectangleShape sky({ (float)SCREEN_W, (float)SCREEN_H });
//    sky.setFillColor(Color(10, 15, 40));
//
//    // Decorative bg columns (city silhouette)
//    vector<RectangleShape> buildings;
//    int bw = 60;
//    for (int i = 0; i < SCREEN_W / bw + 1; i++) {
//        RectangleShape b;
//        float bh = 80.f + (i * 47 % 120);
//        b.setSize({ (float)bw - 4, bh });
//        b.setFillColor(Color(25, 30, 60));
//        b.setPosition(i * bw, 530.f - bh);
//        buildings.push_back(b);
//    }
//
//    // ---- Particles (death/hit) ----
//    struct Particle {
//        CircleShape shape;
//        Vector2f vel;
//        float life = 0.f;
//    };
//    vector<Particle> particles;
//
//    auto spawnParticles = [&](Vector2f pos, Color c, int n = 8) {
//        for (int i = 0; i < n; i++) {
//            Particle p;
//            p.shape.setRadius(4.f);
//            p.shape.setFillColor(c);
//            p.shape.setPosition(pos);
//            float angle = (rand() % 360) * 3.14159f / 180.f;
//            float spd = 2.f + rand() % 4;
//            p.vel = { cos(angle) * spd, sin(angle) * spd };
//            p.life = 30.f;
//            particles.push_back(p);
//        }
//        };
//
//    // ---- Game state ----
//    bool gameOver = false;
//    bool win = false;
//
//    // ============================================================
//    //  Game Loop
//    // ============================================================
//    while (window.isOpen())
//    {
//        // --- Events ---
//        Event event;
//        while (window.pollEvent(event)) {
//            if (event.type == Event::Closed)
//                window.close();
//
//            // Jump
//            if (event.type == Event::KeyPressed) {
//                if ((event.key.code == Keyboard::Z || event.key.code == Keyboard::Up)
//                    && onGround && !gameOver) {
//                    playerVel.y = JUMP_FORCE;
//                    onGround = false;
//                }
//                // Dash (C or LShift)
//                if ((event.key.code == Keyboard::C || event.key.code == Keyboard::LShift)
//                    && canDash && !isDashing && !gameOver) {
//                    isDashing = true;
//                    canDash = false;
//                    dashTimer = 12.f;
//                }
//                // Shoot (X or Space)
//                if ((event.key.code == Keyboard::X || event.key.code == Keyboard::Space)
//                    && !gameOver) {
//                    for (auto& b : bullets) {
//                        if (!b.active) {
//                            b.active = true;
//                            b.velocity = { facingRight ? BULLET_SPEED : -BULLET_SPEED, 0.f };
//                            float bx = player.getPosition().x + (facingRight ? 40.f : -16.f);
//                            float by = player.getPosition().y + 20.f;
//                            b.shape.setPosition(bx, by);
//                            break;
//                        }
//                    }
//                }
//            }
//        }
//
//        if (!gameOver) {
//            // --- Player horizontal movement ---
//            playerVel.x = 0.f;
//            if (!isDashing) {
//                if (Keyboard::isKeyPressed(Keyboard::Right)) { playerVel.x = MOVE_SPEED; facingRight = true; }
//                if (Keyboard::isKeyPressed(Keyboard::Left)) { playerVel.x = -MOVE_SPEED; facingRight = false; }
//            }
//
//            // --- Dash ---
//            if (isDashing) {
//                dashTimer -= 1.f;
//                playerVel.x = facingRight ? MOVE_SPEED * 2.5f : -MOVE_SPEED * 2.5f;
//                if (dashTimer <= 0.f) {
//                    isDashing = false;
//                }
//            }
//
//            // --- Gravity ---
//            playerVel.y += GRAVITY;
//            if (playerVel.y > 18.f) playerVel.y = 18.f;
//
//            // --- Move player ---
//            player.move(playerVel);
//
//            // --- Platform collision ---
//            onGround = false;
//            FloatRect pRect = player.getGlobalBounds();
//            for (auto& plat : platforms) {
//                FloatRect platRect = plat.shape.getGlobalBounds();
//                if (collides(pRect, platRect)) {
//                    // Landing on top
//                    if (playerVel.y >= 0 &&
//                        pRect.top + pRect.height - playerVel.y <= platRect.top + 4.f) {
//                        player.setPosition(player.getPosition().x,
//                            platRect.top - pRect.height);
//                        playerVel.y = 0.f;
//                        onGround = true;
//                        if (!isDashing) canDash = true;
//                    }
//                    // Hitting from below
//                    else if (playerVel.y < 0 &&
//                        pRect.top - playerVel.y >= platRect.top + platRect.height - 4.f) {
//                        player.setPosition(player.getPosition().x,
//                            platRect.top + platRect.height);
//                        playerVel.y = 0.f;
//                    }
//                    // Side collision
//                    else {
//                        if (playerVel.x > 0)
//                            player.setPosition(platRect.left - pRect.width, player.getPosition().y);
//                        else if (playerVel.x < 0)
//                            player.setPosition(platRect.left + platRect.width, player.getPosition().y);
//                        playerVel.x = 0.f;
//                    }
//                }
//            }
//
//            // Screen bounds
//            if (player.getPosition().x < 0)
//                player.setPosition(0, player.getPosition().y);
//            if (player.getPosition().x + 36.f > SCREEN_W)
//                player.setPosition(SCREEN_W - 36.f, player.getPosition().y);
//
//            // Fell off screen
//            if (player.getPosition().y > SCREEN_H + 100) {
//                gameOver = true;
//            }
//
//            // --- Invincibility timer ---
//            if (invTimer > 0.f) invTimer -= 1.f;
//
//            // --- Bullets update ---
//            for (auto& b : bullets) {
//                if (!b.active) continue;
//                b.shape.move(b.velocity);
//                // Off screen
//                if (b.shape.getPosition().x < -20 || b.shape.getPosition().x > SCREEN_W + 20)
//                    b.active = false;
//
//                // Hit platform
//                for (auto& plat : platforms) {
//                    if (collides(b.shape.getGlobalBounds(), plat.shape.getGlobalBounds())) {
//                        spawnParticles(b.shape.getPosition(), Color(100, 220, 255), 5);
//                        b.active = false;
//                    }
//                }
//
//                // Hit enemy
//                for (auto& en : enemies) {
//                    if (!en.alive) continue;
//                    if (b.active && collides(b.shape.getGlobalBounds(), en.shape.getGlobalBounds())) {
//                        en.health--;
//                        en.flashTimer = 8.f;
//                        b.active = false;
//                        spawnParticles(en.shape.getPosition() + Vector2f(20, 24), Color(255, 100, 50), 6);
//                        if (en.health <= 0) {
//                            en.alive = false;
//                            kills++;
//                            spawnParticles(en.shape.getPosition() + Vector2f(20, 24), Color(255, 50, 50), 14);
//                        }
//                    }
//                }
//            }
//
//            // --- Enemies update & damage player ---
//            for (auto& en : enemies) {
//                en.update();
//                if (!en.alive) continue;
//                if (invTimer <= 0.f &&
//                    collides(player.getGlobalBounds(), en.shape.getGlobalBounds())) {
//                    health--;
//                    invTimer = 60.f;
//                    spawnParticles(player.getPosition() + Vector2f(18, 24), Color(60, 180, 255), 8);
//                    if (health <= 0) {
//                        gameOver = true;
//                    }
//                }
//            }
//
//            // Win condition
//            if (kills >= (int)enemies.size()) win = true;
//
//            // --- Particles update ---
//            for (auto& p : particles) {
//                p.shape.move(p.vel);
//                p.vel.y += 0.2f;
//                p.life -= 1.f;
//                Uint8 alpha = (Uint8)(255.f * (p.life / 30.f));
//                Color c = p.shape.getFillColor();
//                c.a = alpha;
//                p.shape.setFillColor(c);
//            }
//            particles.erase(remove_if(particles.begin(), particles.end(),
//                [](const Particle& p) { return p.life <= 0; }), particles.end());
//
//            // --- HP bar ---
//            float hpRatio = max(0, health) / 8.f;
//            hpBar.setSize({ 160.f * hpRatio, 18.f });
//            hpBar.setFillColor(hpRatio > 0.5f ? Color(60, 200, 80) :
//                hpRatio > 0.25f ? Color(220, 180, 0) : Color(220, 50, 50));
//        }
//
//        // ---- Draw ----
//        window.clear();
//        window.draw(sky);
//
//        // Buildings silhouette
//        for (auto& b : buildings) window.draw(b);
//
//        // Platforms
//        for (auto& plat : platforms) window.draw(plat.shape);
//
//        // Enemies
//        for (auto& en : enemies) {
//            if (en.alive) window.draw(en.shape);
//        }
//
//        // Bullets
//        for (auto& b : bullets)
//            if (b.active) window.draw(b.shape);
//
//        // Particles
//        for (auto& p : particles) window.draw(p.shape);
//
//        // Player (flash when invincible)
//        bool showPlayer = (invTimer <= 0.f) || ((int)invTimer % 6 < 3);
//        if (showPlayer) {
//            // Body color changes when dashing
//            player.setFillColor(isDashing ? Color(100, 200, 255) : Color(30, 120, 220));
//            window.draw(player);
//            helmet.setPosition(player.getPosition());
//            window.draw(helmet);
//            // X-Buster arm
//            RectangleShape arm({ 12.f, 10.f });
//            arm.setFillColor(Color(40, 160, 255));
//            arm.setPosition(
//                player.getPosition().x + (facingRight ? 28.f : -8.f),
//                player.getPosition().y + 22.f);
//            window.draw(arm);
//        }
//
//        // HUD — Health
//        window.draw(hpBg);
//        window.draw(hpBar);
//
//        // HUD — kills counter (simple shapes)
//        for (int i = 0; i < (int)enemies.size(); i++) {
//            RectangleShape dot({ 14.f, 14.f });
//            dot.setPosition(20.f + i * 20.f, 48.f);
//            dot.setFillColor(i < kills ? Color(255, 80, 80) : Color(60, 60, 60));
//            window.draw(dot);
//        }
//
//        // ---- Game Over / Win overlay ----
//        if (gameOver || win) {
//            RectangleShape overlay({ (float)SCREEN_W, (float)SCREEN_H });
//            overlay.setFillColor(win ? Color(0, 0, 0, 160) : Color(0, 0, 0, 200));
//            window.draw(overlay);
//
//            // Big text via rectangles (no font needed)
//            // Win: draw 3 green bars
//            // Lose: draw 2 red X shapes
//            if (win) {
//                // W shape in green
//                for (int i = 0; i < 5; i++) {
//                    RectangleShape bar({ 12.f, 60.f });
//                    bar.setFillColor(Color(60, 220, 80));
//                    bar.setPosition(SCREEN_W / 2.f - 80.f + i * 30.f, SCREEN_H / 2.f - 60.f);
//                    window.draw(bar);
//                }
//                // "YOU WIN" dots row
//                for (int i = 0; i < kills; i++) {
//                    CircleShape dot(10.f);
//                    dot.setFillColor(Color(255, 200, 0));
//                    dot.setPosition(SCREEN_W / 2.f - 60.f + i * 28.f, SCREEN_H / 2.f + 30.f);
//                    window.draw(dot);
//                }
//            }
//            else {
//                // X shape in red
//                for (int i = 0; i < 5; i++) {
//                    RectangleShape bar({ 12.f, 80.f });
//                    bar.setFillColor(Color(220, 50, 50));
//                    bar.setRotation(45.f + i * 0.f);
//                    bar.setPosition(SCREEN_W / 2.f - 40.f + i * 18.f, SCREEN_H / 2.f - 60.f);
//                    window.draw(bar);
//                }
//            }
//        }
//
//        window.display();
//    }
//
//    return 0;
//}