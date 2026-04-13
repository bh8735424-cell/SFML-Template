#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <sstream>
#include <string>
#include <fstream>
#include <SFML/Audio.hpp>
#include <sstream>
#include <iomanip>
using namespace std;
using namespace sf;
int main()
{
    bool e = 1;
    Vector2f l(1387.f, 768.f);
    RenderWindow window(VideoMode(l.x, l.y), "goko and seven balls");
    window.setFramerateLimit(20);
    window.setKeyRepeatEnabled(false);
    Music backgroundMusic;
    backgroundMusic.openFromFile("September_Balcony.MP3");
    backgroundMusic.setLoop(true);
    backgroundMusic.setVolume(100.f);
    backgroundMusic.play();
    CircleShape cir(80.f);
    cir.setPosition(200.f, 200.f);
    cir.setFillColor(Color::Blue);
    Texture background;                                                   //////////////
    background.loadFromFile("Gemini_Generated_Image_6gypz6gypz6gypz6.PNG");/////////////////
    Sprite sprt;                                                            //  ///////////////
    sprt.setTexture(background);                                             //  ////////////////
    Texture goko;                                                             /////////////////////////دي بتظبط الصور تجيبها من علي الديسك وتحطها علي الرام   
    goko.loadFromFile("Gemini_Generated_Image_dhj0modhj0modhj0-removebg-preview.PNG");//////////ثم تضعها في الاسبريت ليتم عرضها علي الشاشه
    Sprite spr;                                                                     //////////
    spr.setTexture(goko);                                                          /////////
    spr.setScale(0.5f, 0.5f);                                                      //////// 
    spr.setPosition(0.f, 0.f);//هنا بنقول اللاعب اقف عند ال0وال0
    //بطن جوجو عشان اللاعب ييجي في النص
    background.setRepeated(true);
    sprt.setTextureRect(IntRect(0, 0, 10000, 10000));
    sprt.setPosition(-2500, -2500);
    int n = 0;
    Texture menio;
    menio.loadFromFile("Gemini_Generated_Image_46rajw46rajw46ra.PNG");
    Sprite man;
    man.setTexture(menio);
    man.setScale(1, 1);
    sf::Texture home;
    home.loadFromFile("toppng.com-walking-mario-sprite-2-by-matadusknui-on-deviantart-rpg-maker-vx-mario-sprites-724x503.PNG");
    Sprite bo(home);
    bo.setScale(3, 3);
    bo.setTextureRect(IntRect(44, 2 * 62, 44, 62));
    bo.setPosition(200, 200);
    //View view(Vector2f(bo.getPosition().x + 100, bo.getPosition().y + 100), Vector2f(1000.f, 700.f));//الكاميرا هنا بقولها ابداي خلي المركز بتاعك عند 
    int x = 1; int y = 0;
    while (window.isOpen())
    {
          //view.setCenter(bo.getPosition().x + 100, bo.getPosition().y + 100);
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();
        }

            if (Keyboard::isKeyPressed(Keyboard::Right))
            {
                bo.move(5.f, 0.f);
                y = 3;
                x++;
                x %= 6;
                bo.setTextureRect(IntRect(x * 44, 2 * 62, 44, 62));
            }
            if (Keyboard::isKeyPressed(Keyboard::Left))
            {
                bo.move(-5.f, 0.f);
                y = 3;
                x++;
                x %= 6;
                bo.setTextureRect(IntRect(x * 44, 62, 44, 62));
            }
            if (Keyboard::isKeyPressed(Keyboard::Up))
            {
                bo.move(0.f, -5.f);
                y = 3;
                x++;
                x %= 6;
                bo.setTextureRect(IntRect(x * 44, 3 * 62, 44, 62));
            }
            if (Keyboard::isKeyPressed(Keyboard::Down))
            {
                bo.move(0.f, 5.f);
                y = 3;
                x++;
                x %= 6;
                bo.setTextureRect(IntRect(x * 44, 0 * 62, 44, 62));
            }
            if (Mouse::isButtonPressed(Mouse::Left))
            {
                Vector2i pop = Mouse::getPosition(window);
                //cout << pop.x << ' ' << pop.y << endl;
                if ((pop.x > 555 && pop.x < 857) && (pop.y > 310 && pop.y < 385))
                    e = 0;
            }
            if (Keyboard::isKeyPressed(Keyboard::A))
                spr.move(-5.f, 0.f);
            if (Keyboard::isKeyPressed(Keyboard::D))
                spr.move(5.f, 0.f);
            if (Keyboard::isKeyPressed(Keyboard::W))
                spr.move(0.f, -5.f);
            if (Keyboard::isKeyPressed(Keyboard::S))
                spr.move(0.f, 5.f);
            if (Mouse::isButtonPressed(Mouse::Left))

            {
                Vector2i mo = Mouse::getPosition(window);
                spr.setPosition(mo.x, mo.y);
            }
            if (spr.getGlobalBounds().intersects(cir.getGlobalBounds()))
            {
                cir.setPosition(l.x - cir.getPosition().x, l.y - cir.getPosition().y);
                n += 1;
                cout << n;
            }
            window.clear();
             //window.setView(view);
            window.draw(sprt);
            window.draw(spr);
            window.draw(cir);
            window.draw(bo);
            //if (e)
            //{
            //    window.draw(man);
            //}
            window.display();

        }
        return 0;
    }