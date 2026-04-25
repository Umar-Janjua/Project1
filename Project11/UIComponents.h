#ifndef UICOMPONENT_H
#define UICOMPONENT_H

#include <SFML/Graphics.hpp>  // For using SFML shapes and text
#include <string>  // For managing text input

// InputBox class definition
class InputBox {
public:
    // Constructor to initialize the InputBox with position, size, and font
    InputBox(float x, float y, float width, float height, const sf::Font& font);

    // Function to handle user input
    void update(const sf::Event& event);

    // Function to draw the input box and its text
    void draw(sf::RenderWindow& window);

    // Function to set focus on the input box (to start typing in it)
    void setFocus(bool focus);

    // Function to get the current text inside the input box
    std::string getText() const;

private:
    sf::RectangleShape box;  // Shape of the input box
    sf::Text text;  // Text that will be entered inside the box
    bool focused;  // Whether the input box is focused (can accept input)
};

// Declaration of createInputBox function
void createInputBox(float x, float y, float width, float height, const std::string& label, float& inputValue);

#endif  // UICOMPONENT_H
