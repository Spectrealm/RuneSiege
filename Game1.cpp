#include <SFML/Graphics.hpp>
#include <string>
enum Player { Blue, Red };

struct Cell
{
	int rune = -1; // An empty square 
	Player owner = Blue; // The player who owns the square
};

struct Rune
{
	std::string name; // The rune's name
	int top, right, bottom, left; // The rune's values
	bool legendary; // Whether the rune is legendary
};

const Rune runes[] = {
 { "Hearth", 3, 3, 3, 3, false },
 { "Needle", 1, 5, 1, 1, false },
 { "Lintel", 2, 4, 5, 3, false },
 { "Lark", 5, 2, 1, 2, false },
 { "Mire", 1, 2, 5, 2, false },
 { "Mantle", 2, 2, 2, 5, false },
 { "Brass", 4, 4, 1, 1, false },
 { "Rill", 1, 4, 4, 1, false },
 { "Fallow", 1, 1, 4, 4, false },
 { "Briar", 4, 1, 1, 4, false },
 { "Grain", 4, 2, 4, 2, false },
 { "Vesper", 2, 4, 2, 4, false },
 { "Gable", 5, 1, 3, 2, false },
 { "Shale", 2, 3, 1, 5, false },
 { "Sun Cairn", 7, 4, 4, 4, true },
 { "Deep Crown", 3, 6, 6, 3, true },
 { "Last Bell", 5, 2, 5, 7, true },
};
class Game1


{
	sf::FloatRect BoardSquare(int row, int col)
	{
		return { 266.f + col * 128.f, 80.f + row * 128.f, 112.f, 112.f };
	}
	void DrawBoard()
	{
		for (int row = 0; row < 3; ++row)
		{
			for (int col = 0; col < 3; ++col)
			{
				sf::FloatRect square = BoardSquare(row, col);
				sf::RectangleShape tile({ square.width, square.height });
				tile.setPosition(square.left, square.top);
				tile.setFillColor(sf::Color(40, 50, 64));
				Cell cell = board[row][col];
				if (cell.rune >= 0)
				{
					tile.setFillColor(sf::Color(40, 85, 134));
					if (cell.owner == Red)
						tile.setFillColor(sf::Color(129, 57, 57));
				}
				window.draw(tile);
				if (cell.rune >= 0)
					Text(runes[cell.rune].name, square.left + 8, square.top + 46);
			}
		}
	}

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
	Cell board[3][3];
	sf::RenderWindow window;
	sf::Font font;
	void Initialize()
	{
		window.create(sf::VideoMode(900, 720), "Rune Siege",
			sf::Style::Titlebar | sf::Style::Close);
		window.setFramerateLimit(60);
		board[1][1] = { 0, Blue };		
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
		Text("Rune Siege", 30, 20, 24);
		DrawBoard();
		window.display();
	}
	void Text(std::string words, float x, float y, int size = 18)
	{
		sf::Text text(words, font, size);
		text.setPosition(x, y);
		window.draw(text);
	}

};

int main()
{
	Game1 game;
	game.Run();
}
