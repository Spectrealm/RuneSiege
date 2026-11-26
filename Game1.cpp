#include <SFML/Graphics.hpp>
class Game1

{
public:
	void Run()
	{
		Initialize();
		if (!LoadContent()) return;
		while (window.isOpen())
		{
			Update();
			if (window.isOpen()) Draw();
		}
	}

private:
	sf::RenderWindow window;
	sf::Font font;
	void Initialize()
	{
		window.create(sf::VideoMode(900, 720), "Rune Siege",
			sf::Style::Titlebar | sf::Style::Close);
		window.setFramerateLimit(60);
	}

	bool LoadContent()
	{
		return font.loadFromFile("C:/Windows/Fonts/segoeui.ttf");
	}

	void Update()
	{
		sf::Event event{};
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
		}
	}

	void Draw()
	{
		window.clear(sf::Color(20, 28, 38));
		sf::Text title("Rune Siege", font, 24);
		title.setPosition(30, 20);
		window.draw(title);
		window.display();
	}
};

int main()
{
	Game1 game;
	game.Run();
}
