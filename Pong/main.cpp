#include <SFML/Graphics.hpp>
#include <iostream>

int main()
{
    // Crea una finestra SFML
    sf::RenderWindow window(sf::VideoMode(1920, 1080), "Pong C++ SFML");

    // Imposta il frame rate
    window.setFramerateLimit(60);

    // Crea un rettangolo (player 1)
    sf::RectangleShape player1(sf::Vector2(25.f, 200.f));
    player1.setFillColor(sf::Color::White);
    player1.setPosition(10.f, (1080-200) /2.f); // posizione iniziale

    // Creo un cerchio (pallina)
    sf::CircleShape ball(20.f);
    ball.setFillColor(sf::Color::White);
    ball.setPosition(
        (1920.f - ball.getRadius() *2) /2.f,
        (1080.f - ball.getRadius() *2) /2.f
    );

    // Creo un rettangiolo (player 2)
    sf::RectangleShape player2(sf::Vector2(25.f, 200.f));
    player2.setFillColor(sf::Color::White);
    player2.setPosition(1920.f - 10.f - 25.f, (1080-200)/2.f); 

    float speed = 400.f; // velocità in pixel/secondo
    sf::Vector2f velocity(-200.f, -150.f);

    // Clock per gestire il movimento in base al tempo
    sf::Clock clock;

    // Punti player
    int player1Points = 0;
    int player2Points = 0;

    sf::Font font;
    font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf");
    sf::Text scoreText("0 - 0", font, 40);
    scoreText.setFillColor(sf::Color::White);
    // ottieni la dimensione del testo
    sf::FloatRect textRect = scoreText.getLocalBounds();
    // posizione centrale orizzontale
    scoreText.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
    scoreText.setPosition(1920 / 2.0f, 20); // 1920 = larghezza finestra, 20 = distanza dall’alto

    //Main Loop
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // Calcola il tempo trascorso
        float deltaTime = clock.restart().asSeconds();

        // Movimento con le frecce (player 2)
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
            player2.move(0.f, -speed * deltaTime);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
            player2.move(0.f, speed * deltaTime);

        // Movimento con W e S (player 1)
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::W))
            player1.move(0.f, -speed * deltaTime);
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::S))
            player1.move(0.f, speed * deltaTime);


        //Movimento pallina
        ball.move(velocity *deltaTime); 

        // Collisione con bordi finestra
        if (ball.getPosition().y <= 0 || ball.getPosition().y + ball.getRadius()*2 >= 1080)
            velocity.y = -velocity.y;

        if (ball.getPosition().x <= 0 || ball.getPosition().x + ball.getRadius()*2 >= 1920)
            velocity.x = -velocity.x;
        
        if(ball.getPosition().x <= 0){
            player2Points +=1;
            ball.setPosition(
                (1920.f - ball.getRadius() *2) /2.f,
                (1080.f - ball.getRadius() *2) /2.f
            );
            velocity.x = -200.f;
            velocity.y = -150.f;
        }

        if(ball.getPosition().x + ball.getRadius()*2 >=1920){
            player1Points +=1;
            ball.setPosition(
                (1920.f - ball.getRadius() *2) /2.f,
                (1080.f - ball.getRadius() *2) /2.f
            );
            velocity.x = 200.f;
            velocity.y = -150.f;
        }


        //Collisione bordi player 1
        sf::Vector2f posPlayer1 = player1.getPosition();
        float player1Height = player1.getSize().y;
        
        if(posPlayer1.y < 0)
            player1.setPosition(posPlayer1.x, 0);
        if(posPlayer1.y + player1Height > 1080)
            player1.setPosition(posPlayer1.x, 1080-player1Height);

        //Collisione bordi player 2
        sf::Vector2f posPlayer2 = player2.getPosition();
        float player2Height = player2.getSize().y;
        
        if(posPlayer2.y < 0)
            player2.setPosition(posPlayer2.x, 0);
        if(posPlayer2.y + player1Height > 1080)
            player2.setPosition(posPlayer2.x, 1080-player1Height);

        // Collisione con paddle    
        if (player1.getGlobalBounds().intersects(ball.getGlobalBounds())) {
            velocity.x = -velocity.x; // cambia direzione orizzontale
            std::cout << "Collisione!\n";

            velocity.x *= 1.1f;
            velocity.y *= 1.1f;
        }
        if(player2.getGlobalBounds().intersects(ball.getGlobalBounds())){
            velocity.x = -velocity.x;
            std::cout << "Collisione!\n";

            velocity.x *= 1.1f;
            velocity.y *= 1.1f;
        };

        scoreText.setString(std::to_string(player1Points) + " - " + std::to_string(player2Points));


        // Pulizia schermo
        window.clear(sf::Color::Black);

        // Disegna i player
        window.draw(player1);
        window.draw(player2);
        window.draw(ball);

        // Stampa dei punti aggiornati
        window.draw(scoreText);

        // Mostra tutto
        window.display();
    }

    return 0;
}

/*
g++ main.cpp -o pong -lsfml-graphics -lsfml-window -lsfml-system 
./pong
*/