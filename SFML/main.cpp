#include <SFML/Graphics.hpp>
using namespace sf;


int main() {
	RenderWindow window(VideoMode(800, 600), "HELLO SFML");
	CircleShape circle(50);
	circle.setPosition(100, 100);
	circle.setFillColor(Color::Red);
	while (window.isOpen())

	{
		Event event = Event();
		while (window.pollEvent(event))
		{
			if (event.type == Event::Closed)
				window.close();


			window.clear();
			window.draw(circle);
			window.display();


		}


	}
}
//origin from  top of screeen Y axis//
//y increase downwards//
//x increase rightwards//
//while loop for keep window open//
//pollEvent for event handling//
//window.close() for closing window//
//how to make a circle shape//
//setPosition for position of circle//
//how rectangle shape//
//setFillColor for color of shape//
/*RectangleShape rectangle(Vector2f(120, 60));
rectangle.setPosition(300, 300);
window .draw(rectangle);
rectangle.setFillColor(Color::Green);
//draw rectangle shape//
window.display();
//display window contents//
nafe.set Texture(&hello);
//set texture to shape*/
