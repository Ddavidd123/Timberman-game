
#include <SFML/Graphics.hpp>

#include <SFML/Audio.hpp>

#include <iostream>
#include <sstream>
#include <array>

//omogucavanje lakseg pisanja koda sa "using namespace"

using namespace sf;

//deklaracija funkcija
void updateBranches(int seed);
const int NUM_BRANCHES = 6;


//gde je igrac/grana
//levo ili desno
enum class side { LEFT, RIGHT, NONE };
side branchPositions[NUM_BRANCHES];



int main()
{
    //pravljenje video mod objekta
    VideoMode vm({ 1920u, 1080u }); //sirina visinas

    //Pravljenje otvorenog prozora za igru
    RenderWindow window(vm, "Timber!!!", State::Fullscreen);

    //Pravljenje teksture koja drzi grafiku u GPU
    Texture textureBackground;

    //ucitavanje grafike u teksteru
    textureBackground.loadFromFile("graphics/background.png");

    //pravljenje sprite-a
    Sprite spriteBackground(textureBackground);




    //postavljanje pozadine spriteBackground da pokriva ekran
    spriteBackground.setPosition({ 0,0 });

    //pravljenje sprite drveta

    //pravljenje texture
    Texture textureTree;

    textureTree.loadFromFile("graphics/tree.png");

    //postavljanje sprite-a drveta
    Sprite spriteTree(textureTree);

    spriteTree.setPosition({ 810,0 });


    //posto pcela treba da se krece kod ce biti malo drugaciji ali slican dosta
    //deklarisemo jos dve promenljvie za pcelu

    //priprema texture pcele
    Texture textureBee;
    textureBee.loadFromFile("graphics/bee.png");
    Sprite spriteBee(textureBee);

    spriteBee.setPosition({ 0,800 });

    //da li se pcela trenutno krece
    bool beActive = false;

    //koliko brzo pcela moze da leti
    float beeSpeed = 0.0f;


    //priprema texture oblaka
    //pravljenje tri sprajt oblaka od jedne texture
    Texture textureCloud;
    textureCloud.loadFromFile("graphics/cloud.png");
    Sprite spriteCloud1(textureCloud);
    Sprite spriteCloud2(textureCloud);
    Sprite spriteCloud3(textureCloud);

    spriteCloud1.setPosition({ 0,0 });
    spriteCloud2.setPosition({ 0, 250 });
    spriteCloud3.setPosition({ 0, 500 });

    //da li su oblaci trenutno na ekranu
    bool cloud1Active = false;
    bool cloud2Active = false;
    bool cloud3Active = false;

    //koja je brzina svakog objekta
    float cloud1Speed = 0.0f;
    float cloud2Speed = 0.0f;
    float cloud3Speed = 0.0f;

    //promenljive za kontrolu samog vremena
    Clock clock;

    //Vremenska linija 
    RectangleShape timeBar;
    float timeBarStartWidth = 400;
    float timeBarHeight = 80;
    timeBar.setSize({ timeBarStartWidth,timeBarHeight });
    timeBar.setFillColor(Color::Red);
    timeBar.setPosition({ (1920 / 2) - timeBarStartWidth / 2,980 });

    Time gameTimeTotal;
    float timeRemaining = 6.0f;
    float timeBarWidthPerSecond = timeBarStartWidth / timeRemaining;
    //prati da li igrica radi
    bool paused = true;

    int score = 0;
    sf::Font font;
    if (!font.openFromFile("fonts/KOMIKAP_.ttf"))
    {

        std::cout << "Nisam uspeo da otvorim font!\n";
    }

    // kreiramo tekstove - prvo ide font, pa string, pa veličina
    sf::Text messageText(font, "Press Enter to start!", 75);
    sf::Text scoreText(font, "Score = 0", 100);

    // boja
    messageText.setFillColor(sf::Color::White);
    scoreText.setFillColor(sf::Color::White);

    //pozicioniranje teksta

    FloatRect textRect = messageText.getLocalBounds();

    messageText.setOrigin({
        textRect.position.x + textRect.size.x / 2.f,
        textRect.position.y + textRect.size.y / 2.f
        });

    messageText.setPosition({ 1920 / 2.0f,1080 / 2.0f });

    scoreText.setPosition({ 20,20 });



    //postavljanje teksture za svaki sprajt grane

    // priprema šest grana
    Texture textureBranch;
    if (!textureBranch.loadFromFile("graphics/branch.png"))
    {
        std::cout << "Nisam uspeo da ucitam branch.png\n";
    }

    // napravi niz spritova grana – svaki se PRAVI sa teksturom
    std::array<Sprite, NUM_BRANCHES> branches = {
        Sprite(textureBranch),
        Sprite(textureBranch),
        Sprite(textureBranch),
        Sprite(textureBranch),
        Sprite(textureBranch),
        Sprite(textureBranch)
    };

    // postavljanje početnih pozicija i origins
    for (int i = 0; i < NUM_BRANCHES; i++)
    {
        branches[i].setPosition({ -2000.f, -2000.f });
        branches[i].setOrigin({ 220.f, 20.f });
    }

    updateBranches(1);
    updateBranches(2);
    updateBranches(3);
    updateBranches(4);
    updateBranches(5);

    //priprema igraca
    Texture texturePlayer;
    texturePlayer.loadFromFile("graphics/player.png");
    Sprite spritePlayer(texturePlayer);
    spritePlayer.setPosition({ 580,720 });

    //Igrac pocinje na levoj strani
    side playerSide = side::LEFT;

    //priprema spomenika RIP - rest In Peace 
    Texture textureRip;
    textureRip.loadFromFile("graphics/rip.png");
    Sprite spriteRip(textureRip);
    spriteRip.setPosition({ 600,860 });


    //priprema sekire
    Texture textureAxe;
    textureAxe.loadFromFile("graphics/axe.png");
    Sprite spriteAxe(textureAxe);
    spriteAxe.setPosition({700,830});

    //poravnanje sekire sa drvetom
    const float AXE_POSITION_LEFT = 700;
    const float AXE_POSITION_RIGHT = 1075;
    
    //priprema letece cepanica
    Texture textureLog;
    textureLog.loadFromFile("graphics/log.png");
    Sprite spriteLog(textureLog);
    spriteLog.setPosition({ 810, 720 });

    //jos neke promenljive vezane za cepanicu
    bool logActive = false;
    float logSpeedX = 1000;
    float logSpeedY = -1500;




    

    while (window.isOpen())
    {
        /*
        ###########################
        Obrada ulaza od igraca
        ###########################
        */

        if (Keyboard::isKeyPressed(Keyboard::Key::Escape))
        {
            window.close();
        }

        //pocetak igrice
        if (Keyboard::isKeyPressed(Keyboard::Key::Enter))
        {
            paused = false;

            //vracanje vremena i rezultata na pocetak
            score = 0;
            timeRemaining = 5;
        }
        /*
        ##########################
        Azuriranje scene
        ##########################
        */

        if (!paused) //ako nije pauziranja izvrsi
        {

            //Merenje vremena
            Time dt = clock.restart();

            //oduzimanje od preostale kolicine vremena
            timeRemaining -= dt.asSeconds();

            //podesavanje velicine vremenske linije
            timeBar.setSize({ timeBarWidthPerSecond * timeRemaining,timeBarHeight });

            if (timeRemaining <= 0.0f)
            {
                //pauziranje igrice ako je vreme isteklo
                paused = true;

                //promena poruke za igrace
                messageText.setString("Out of time!!");

                //podesavanje pozicije teksta prema novoj duzini
                FloatRect textRect = messageText.getLocalBounds();
                messageText.setOrigin({ textRect.position.x + textRect.size.x / 2.0f,textRect.position.y + textRect.size.y / 2.0f });
                messageText.setPosition({ 1920 / 2.0f,1080 / 2.0f });
            }

            //postavka pcele
            if (!beActive)
            {
                //koja je brzina pcele
                srand((int)time(0));
                beeSpeed = (rand() % 200) + 200;

                //na kojoj visini je pcela
                srand((int)time(0) * 10);
                float height = (rand() % 500) + 500;
                spriteBee.setPosition({ 2000, height });
                beActive = true;
            }
            else {
                //pomeranje pcele
                spriteBee.setPosition(
                    { spriteBee.getPosition().x - (beeSpeed * dt.asSeconds()),
                      spriteBee.getPosition().y }
                );
                //da li je pcela stigla na levu ivicu ekrana
                if (spriteBee.getPosition().x < -100)
                {
                    //podsevanje da u sl kadru imamo novu pcelu
                    beActive = false;
                }
            }

            //upravljanje oblacima oblak broj 1
            if (!cloud1Active)
            {
                //znaci ako je oblak neaktivann
                //koja je brzina oblaka
                srand((int)time(0) * 10);
                cloud1Speed = (rand() % 200);

                srand((int)time(0) * 10);
                float height = (rand() % 150);
                spriteCloud1.setPosition({ -200,height });
                cloud1Active = true;
            }
            else {
                spriteCloud1.setPosition({ spriteCloud1.getPosition().x + (cloud1Speed * dt.asSeconds()), spriteCloud1.getPosition().y });

                //da li je oblak stigao do desne ivice ekrana
                if (spriteCloud1.getPosition().x > 1920)
                {
                    //podesavanje da u sledecem kadru imamo novi objekat
                    cloud1Active = false;
                }


            }

            //oblak broj 2
            if (!cloud2Active)
            {
                srand((int)time(0) * 20);
                cloud2Speed = (rand() % 200);

                //koja je visina oblaka
                srand((int)time(0) * 20);

                float height = (rand() % 300) - 150;
                spriteCloud2.setPosition({ -200, height });
                cloud2Active = true;

            }
            else {
                spriteCloud2.setPosition({ spriteCloud2.getPosition().x + (cloud2Speed * dt.asSeconds()), spriteCloud2.getPosition().y });
                if (spriteCloud2.getPosition().x > 1920)
                {
                    //podesavanje da u sledeci kadar imamo novi oblik
                    cloud2Active = false;

                }
            }

            if (!cloud3Active)
            {
                //koja je brzina oblaka
                srand((int)time(0) * 30);
                cloud3Speed = (rand() % 200);

                //koja je visina oblaka
                srand((int)time(0) * 30);
                float height = (rand() % 450) - 150;
                spriteCloud3.setPosition({ -200,height });
                cloud3Active = true;
            }
            else {
                spriteCloud3.setPosition({ spriteCloud3.getPosition().x + (cloud3Speed * dt.asSeconds()),spriteCloud3.getPosition().y });

                if (spriteCloud3.getPosition().x > 1920)
                {
                    //podesavanje da u sledecem kadru immamo novi oblik
                    cloud3Active = false;
                }
            }

            //azuriranje teksta za rezultat
            std::stringstream ss;
            ss << "SCORE = " << score;
            scoreText.setString(ss.str());

            //azuriranje sprajtova grana
            for (int i = 0; i < NUM_BRANCHES; i++)
            {
                float height = i * 150;
                if (branchPositions[i] == side::LEFT)
                {
                    //stavljanje sprajta na levu stranu
                    branches[i].setPosition({ 610,height });

                    //prevrtanje sprajta na suprotnu stranu
                    branches[i].setScale({ -1.f, 1.f });
                }
                else if (branchPositions[i] == side::RIGHT)
                {
                    //stavljanje sprajta na desnu stranu
                    branches[i].setPosition({ 1330,height });
                    //postavljanje rotacije sprajta na normalnu
                    branches[i].setScale({ 1.f, 1.f });
                }
                else {
                    //Sakrivanje grane
                    branches[i].setPosition({ 3000,height });
                }
            }
        }// kraj za if(!paused)

       

        /*
        #########################
        Crtanje Scene
        #########################
        */

        //Brisanje svega iz prethodnog kadra
        window.clear();

        //ovde cemo crtati scenu
        
        //crtanje pozadine
        window.draw(spriteBackground);

        //crtanje oblaka
        window.draw(spriteCloud1);
        window.draw(spriteCloud2);
        window.draw(spriteCloud3);

        //crtanje grana
        for (int i = 0; i < NUM_BRANCHES; i++)
        {
            window.draw(branches[i]);
        }
       

        //crtanje drveta
        window.draw(spriteTree);

        //crtanje igraca
        window.draw(spritePlayer);

        //crtanje sekire
        window.draw(spriteAxe);

        //crtanje cepanice
        window.draw(spriteLog);

        //crtanje spomenika
        window.draw(spriteRip);

        //crtanje pcele
        window.draw(spriteBee);

        //crtanje rezultata
        window.draw(scoreText);

        //crtanje vremenske linije
        window.draw(timeBar);

        if (paused) //ako je pauzirana igra
        {
            window.draw(messageText);
        }


        //prikazivanje svega sto smo upravo nacrtali
        window.display();
    }
    return 0;
}

//definicija funkcije
void updateBranches(int seed)
{
    //pomeranje svih grana na dole za jedno mesto
    for (int j = NUM_BRANCHES - 1; j > 0; j--)
    {
        branchPositions[j] = branchPositions[j - 1];
    }

    //izrastanje nove grane na poziciji 0
    //LEFT RIGHT ILI NONE
    srand((int)time(0) + seed);
    int r = (rand() % 5);
    switch (r)
    {
    case 0:
        branchPositions[0] = side::LEFT;
        break;
    case 1:
        branchPositions[0] = side::RIGHT;
        break;
    default:
        branchPositions[0] = side::NONE;
        break;
    }
   
   
}
