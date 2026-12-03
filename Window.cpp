#include <SFML/Graphics.hpp>
#include "Board.h"

int main()
{
	sf::RenderWindow window(sf::VideoMode(800, 800), "Chess");
	Board board;
	board.InitChess();
	board.WindowResize(window.getSize().x, window.getSize().y);  // Нужно из-за особенности как рисуется доска.

	while (window.isOpen())
	{
		sf::Event event;

		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
			if (event.type == sf::Event::Resized)  // Создание новой видимой области при изменении размера окна.
			{
				sf::FloatRect visibleArea(0, 0, event.size.width, event.size.height);
				window.setView(sf::View(visibleArea));
				board.WindowResize(window.getSize().x, window.getSize().y);
			}

			board.HandleEvent(event, window);
			// Сюда добавлять логику.
		}

		window.clear();

		sf::RectangleShape background(sf::Vector2f(window.getSize().x, window.getSize().y));
		background.setFillColor(sf::Color(40, 40, 40));
		window.draw(background);

		// Сюда добавлять отрисовку.

		board.Draw(window);

		window.display();
	}

	return 0;
}