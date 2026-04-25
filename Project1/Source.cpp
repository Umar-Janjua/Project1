#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cctype>
#include<cstdlib>
#include <iomanip>
#include<cmath>
#include <fstream>


// Function prototypes
void handleRouteSearch(sf::RenderWindow& window, sf::Font& font);
void mainMenu(sf::RenderWindow& window, sf::Font& font);
void bookingCancellationPrompt(sf::RenderWindow& window, sf::Font& font, const std::string& fare);
void bookingDetailsPrompt(sf::RenderWindow& window, sf::Font& font, const std::string& pickup, const std::string& dropoff, const std::string& fare);
void driverSelection(sf::RenderWindow& window, sf::Font& font, const std::string& pickupLocation, const std::string& dropoffLocation, const std::string& carType);
void viewBooking(sf::RenderWindow& window, sf::Font& font);
void startRide(sf::RenderWindow& window, sf::Font& font, const std::string& selectedCar);

void paymentMethod(sf::RenderWindow& window, sf::Font& font, const std::string& fare, const std::string& pickup, const std::string& dropoff);

// Function to create a button
sf::RectangleShape createButton(float x, float y, float width, float height, const std::string& textStr, sf::Font& font) {
    sf::RectangleShape button(sf::Vector2f(width, height));
    button.setPosition(static_cast<float>(x), static_cast<float>(y));
    button.setFillColor(sf::Color::Green);
    button.setOutlineColor(sf::Color::Black);
    button.setOutlineThickness(2);

    sf::Text buttonText(textStr, font, 30);
    buttonText.setFillColor(sf::Color::White);
    buttonText.setPosition(static_cast<float>(x) + 20, static_cast<float>(y) + 10); // Position the text inside the button

    return button;
}
// Function to handle booking cancellation prompt

// Payment Method Function where booking cancellation prompt is integrated
// Function to handle booking details input from user
void bookingDetailsPrompt(sf::RenderWindow& window, sf::Font& font, const std::string& pickup, const std::string& dropoff, const std::string& fare) {
    // Load background texture
    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("menu_background.jpg")) {
        std::cerr << "Error loading background image!" << std::endl;
    }
    sf::Sprite backgroundSprite(backgroundTexture);

    // Title
    sf::Text title("Booking Details", font, 40);
    title.setFillColor(sf::Color::White);
    title.setOutlineThickness(2);
    title.setOutlineColor(sf::Color::Black);
    title.setPosition(230, 50);

    // Fare Information
    sf::Text fareText("Fare: " + fare, font, 30);
    fareText.setFillColor(sf::Color::White);
    fareText.setOutlineThickness(2);
    fareText.setOutlineColor(sf::Color::Black);
    fareText.setPosition(250, 120);

    // Pickup and Dropoff Information
    sf::Text pickupDropoff("Pickup: " + pickup + " | Dropoff: " + dropoff, font, 25);
    pickupDropoff.setFillColor(sf::Color::White);
    pickupDropoff.setOutlineThickness(2);
    pickupDropoff.setOutlineColor(sf::Color::Black);
    pickupDropoff.setPosition(250, 170);

    // Name Field Label
    sf::Text nameLabel("Enter your Name:", font, 30);
    nameLabel.setFillColor(sf::Color::White);
    nameLabel.setOutlineThickness(2);
    nameLabel.setOutlineColor(sf::Color::Black);
    nameLabel.setPosition(250, 220);

    // Name Input Field
    sf::RectangleShape nameField(sf::Vector2f(400, 50));
    nameField.setPosition(250, 270);
    nameField.setFillColor(sf::Color::White);
    nameField.setOutlineColor(sf::Color::Black);
    nameField.setOutlineThickness(2);

    sf::Text nameInputText("", font, 25);
    nameInputText.setFillColor(sf::Color::Black);
    nameInputText.setOutlineThickness(1);
    nameInputText.setOutlineColor(sf::Color::Black);
    nameInputText.setPosition(260, 280);

    // Mobile Field Label
    sf::Text mobileLabel("Enter your Mobile Number:", font, 30);
    mobileLabel.setFillColor(sf::Color::White);
    mobileLabel.setOutlineThickness(2);
    mobileLabel.setOutlineColor(sf::Color::Black);
    mobileLabel.setPosition(250, 340);

    // Mobile Input Field
    sf::RectangleShape mobileField(sf::Vector2f(400, 50));
    mobileField.setPosition(250, 390);
    mobileField.setFillColor(sf::Color(200, 200, 200)); // Initially grayed out
    mobileField.setOutlineColor(sf::Color::Black);
    mobileField.setOutlineThickness(2);

    sf::Text mobileInputText("", font, 25);
    mobileInputText.setFillColor(sf::Color::Black);
    mobileInputText.setOutlineThickness(1);
    mobileInputText.setOutlineColor(sf::Color::Black);
    mobileInputText.setPosition(260, 400);

    // Submit Button
    sf::RectangleShape buttonSubmit(sf::Vector2f(300, 50));
    buttonSubmit.setPosition(300, 470);
    buttonSubmit.setFillColor(sf::Color(0, 0, 0, 0)); // Transparent
    buttonSubmit.setOutlineColor(sf::Color::White);
    buttonSubmit.setOutlineThickness(3);

    sf::Text buttonSubmitText("Submit", font, 30);
    buttonSubmitText.setFillColor(sf::Color::White);
    buttonSubmitText.setOutlineThickness(2);
    buttonSubmitText.setOutlineColor(sf::Color::Black);
    buttonSubmitText.setPosition(
        buttonSubmit.getPosition().x + (buttonSubmit.getSize().x - buttonSubmitText.getLocalBounds().width) / 2,
        buttonSubmit.getPosition().y + (buttonSubmit.getSize().y - buttonSubmitText.getCharacterSize()) / 2 - 5
    );

    std::string userName = "";
    std::string userMobile = "";

    // To track current input state
    enum InputState { ENTERING_NAME, ENTERING_MOBILE, READY_TO_SUBMIT };
    InputState currentState = ENTERING_NAME;

    while (window.isOpen()) {
        sf::Event event;
        sf::Vector2f mousePos(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y);

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::TextEntered) {
                char enteredChar = static_cast<char>(event.text.unicode);

                if (currentState == ENTERING_NAME) {
                    if (enteredChar == '\b' && !userName.empty()) { // Handle backspace
                        userName.pop_back();
                    }
                    else if (enteredChar >= 32 && enteredChar <= 126 && userName.size() < 30) { // Printable characters
                        userName += enteredChar;
                    }
                    else if (enteredChar == '\r' || enteredChar == '\n') { // Press Enter to proceed
                        if (!userName.empty()) {
                            currentState = ENTERING_MOBILE;
                            mobileField.setFillColor(sf::Color::White); // Enable mobile input
                        }
                    }
                }
                else if (currentState == ENTERING_MOBILE) {
                    if (enteredChar == '\b' && !userMobile.empty()) { // Handle backspace
                        userMobile.pop_back();
                    }
                    else if (std::isdigit(enteredChar) && userMobile.size() < 11) { // Allow only digits, max length 11
                        userMobile += enteredChar;
                    }
                }
            }

            if (event.type == sf::Event::KeyPressed) {
                if (currentState == ENTERING_MOBILE && event.key.code == sf::Keyboard::Enter) {
                    if (userMobile.size() == 11) {
                        currentState = READY_TO_SUBMIT; // Ready for submission
                    }
                }
            }

            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    if (currentState == READY_TO_SUBMIT && buttonSubmit.getGlobalBounds().contains(mousePos)) {
                        if (!userName.empty() && userMobile.size() == 11) {
                            std::cout << "User Name: " << userName << std::endl;
                            std::cout << "User Mobile: " << userMobile << std::endl;
                            std::cout << "Booking Confirmed!" << std::endl;

                            // Save user details to file
                            std::ofstream outputFile("selected_car.txt", std::ios::app);  // Open in append mode
                            if (outputFile.is_open()) {
                                std::string userDetails = "\nUser: " + userName + "\nMobile: " + userMobile + "\n";
                                outputFile << userDetails;
                                outputFile.close();
                                std::cout << "User information saved to file." << std::endl;
                            }
                            else {
                                std::cerr << "Error opening file for writing!" << std::endl;
                            }

                            // Go back to main menu
                            mainMenu(window, font);
                        }
                        else {
                            std::cout << "Invalid input. Please try again." << std::endl;
                        }
                    }
                }
            }
        }

        if (buttonSubmit.getGlobalBounds().contains(mousePos) && currentState == READY_TO_SUBMIT) {
            buttonSubmit.setFillColor(sf::Color(0, 0, 255, 128)); // Blue hover effect
        }
        else {
            buttonSubmit.setFillColor(sf::Color(0, 0, 0, 0)); // Transparent
        }

        nameInputText.setString(userName);
        mobileInputText.setString(userMobile);

        window.clear();
        window.draw(backgroundSprite);
        window.draw(title);
        window.draw(fareText);
        window.draw(pickupDropoff);
        window.draw(nameLabel);
        window.draw(nameField);
        window.draw(nameInputText);
        window.draw(mobileLabel);
        window.draw(mobileField);
        window.draw(mobileInputText);

        if (currentState == READY_TO_SUBMIT) {
            window.draw(buttonSubmit);
            window.draw(buttonSubmitText);
        }

        window.display();
    }
}







void paymentMethod(sf::RenderWindow& window, sf::Font& font, const std::string& fare, const std::string& pickup, const std::string& dropoff) {
    // Load background texture
    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("menu_background.jpg")) {
        std::cerr << "Error loading background image!" << std::endl;
    }
    sf::Sprite backgroundSprite(backgroundTexture);

    // Title of the payment screen
    sf::Text title("Payment Method", font, 40);
    title.setFillColor(sf::Color::White);
    title.setOutlineThickness(2);
    title.setOutlineColor(sf::Color::Black);
    title.setPosition(230, 50);

    // Title border
    sf::RectangleShape titleBorder;
    titleBorder.setSize(sf::Vector2f(title.getLocalBounds().width + 20, title.getLocalBounds().height + 20));
    titleBorder.setPosition(title.getPosition().x - 10, title.getPosition().y - 10);
    titleBorder.setFillColor(sf::Color::Transparent);
    titleBorder.setOutlineColor(sf::Color::Black);
    titleBorder.setOutlineThickness(3);

    // Define button properties
    float buttonWidth = 400.f;
    float buttonHeight = 60.f;
    float buttonSpacing = 30.f;
    float startX = 200.f;
    float startY = 150.f;

    // Buttons
    sf::RectangleShape buttonCash(sf::Vector2f(buttonWidth, buttonHeight));
    buttonCash.setPosition(startX, startY);
    buttonCash.setFillColor(sf::Color::Transparent);
    buttonCash.setOutlineColor(sf::Color::Black);
    buttonCash.setOutlineThickness(2);

    sf::RectangleShape buttonCard(sf::Vector2f(buttonWidth, buttonHeight));
    buttonCard.setPosition(startX, startY + buttonHeight + buttonSpacing);
    buttonCard.setFillColor(sf::Color::Transparent);
    buttonCard.setOutlineColor(sf::Color::Black);
    buttonCard.setOutlineThickness(2);

    sf::RectangleShape buttonCancel(sf::Vector2f(buttonWidth, buttonHeight));
    buttonCancel.setPosition(startX, startY + 2 * (buttonHeight + buttonSpacing));
    buttonCancel.setFillColor(sf::Color::Transparent);
    buttonCancel.setOutlineColor(sf::Color::Black);
    buttonCancel.setOutlineThickness(2);

    // Button text
    sf::Text buttonCashText("Pay with Cash", font, 30);
    buttonCashText.setFillColor(sf::Color::White);
    buttonCashText.setOutlineThickness(1);
    buttonCashText.setOutlineColor(sf::Color::Black);
    buttonCashText.setPosition(
        buttonCash.getPosition().x + (buttonCash.getSize().x - buttonCashText.getLocalBounds().width) / 2,
        buttonCash.getPosition().y + (buttonCash.getSize().y - buttonCashText.getCharacterSize()) / 2
    );

    sf::Text buttonCardText("Pay with Card", font, 30);
    buttonCardText.setFillColor(sf::Color::White);
    buttonCardText.setOutlineThickness(1);
    buttonCardText.setOutlineColor(sf::Color::Black);
    buttonCardText.setPosition(
        buttonCard.getPosition().x + (buttonCard.getSize().x - buttonCardText.getLocalBounds().width) / 2,
        buttonCard.getPosition().y + (buttonCard.getSize().y - buttonCardText.getCharacterSize()) / 2
    );

    sf::Text buttonCancelText("Cancel Booking", font, 30);
    buttonCancelText.setFillColor(sf::Color::White);
    buttonCancelText.setOutlineThickness(1);
    buttonCancelText.setOutlineColor(sf::Color::Black);
    buttonCancelText.setPosition(
        buttonCancel.getPosition().x + (buttonCancel.getSize().x - buttonCancelText.getLocalBounds().width) / 2,
        buttonCancel.getPosition().y + (buttonCancel.getSize().y - buttonCancelText.getCharacterSize()) / 2
    );

    // Fare text
    sf::Text fareText("Fare: " + fare, font, 30);
    fareText.setFillColor(sf::Color::White);
    fareText.setOutlineThickness(1);
    fareText.setOutlineColor(sf::Color::Black);
    fareText.setPosition(240, 500);

    // Fare border
    sf::RectangleShape fareBorder;
    fareBorder.setSize(sf::Vector2f(fareText.getLocalBounds().width + 20, fareText.getLocalBounds().height + 20));
    fareBorder.setPosition(230, 500);
    fareBorder.setFillColor(sf::Color::Transparent);
    fareBorder.setOutlineColor(sf::Color::Black);
    fareBorder.setOutlineThickness(2);

    while (window.isOpen()) {
        sf::Event event;
        sf::Vector2f mousePos(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y);

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            // Handle mouse click events
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                if (buttonCash.getGlobalBounds().contains(mousePos)) {
                    std::cout << "Payment Successful: Cash" << std::endl;
                    bookingDetailsPrompt(window, font, pickup, dropoff, fare);
                }
                else if (buttonCard.getGlobalBounds().contains(mousePos)) {
                    std::cout << "Payment Successful: Card" << std::endl;
                    bookingDetailsPrompt(window, font, pickup, dropoff, fare);
                }
                else if (buttonCancel.getGlobalBounds().contains(mousePos)) {
                    std::cout << "Booking Cancelled" << std::endl;
                    window.close();
                }
            }
        }

        // Hover effects
        buttonCash.setFillColor(buttonCash.getGlobalBounds().contains(mousePos) ? sf::Color(0, 0, 255, 128) : sf::Color::Transparent);
        buttonCard.setFillColor(buttonCard.getGlobalBounds().contains(mousePos) ? sf::Color(0, 0, 255, 128) : sf::Color::Transparent);
        buttonCancel.setFillColor(buttonCancel.getGlobalBounds().contains(mousePos) ? sf::Color(0, 0, 255, 128) : sf::Color::Transparent);

        // Draw elements
        window.clear();
        window.draw(backgroundSprite);
        window.draw(titleBorder);
        window.draw(title);
        window.draw(buttonCash);
        window.draw(buttonCashText);
        window.draw(buttonCard);
        window.draw(buttonCardText);
        window.draw(buttonCancel);
        window.draw(buttonCancelText);
        window.draw(fareBorder);
        window.draw(fareText);
        window.display();
    }
}



// Structure to represent a driver
std::string carType;

// Define the Driver struct

struct Driver {
    std::string name;
    std::string car;
    int fare;
    std::string arrivalTime;
    std::string phoneNumber;

    Driver(const std::string& n, const std::string& c, int f, const std::string& a)
        : name(n), car(c), fare(f), arrivalTime(a) {}
};

struct Booking {
    Driver driver;
    std::string pickupLocation;
    std::string dropoffLocation;
    std::string bookingTime;
    std::string phoneNumber;
    std::string carType;       // Type of car, e.g. Mini, Sedan, SUV
    std::string selectedCar;
    bool rideStarted = false;
    bool rideCompleted = false;
    int rating = 0;

    Booking() : driver("", "", 0, "") {}
};

Booking currentBooking;

// Function to generate random drivers with recommended fares
// Function to generate drivers with different cars based on the car type
std::string getCarName(const std::string& carType) {
    if (carType == "mini") {
        return "Suzuki Alto";
    }
    else if (carType == "sedan") {
        return "Toyota Corolla";
    }
    else if (carType == "suv") {
        return "Kia Sportage";
    }
    else {
        return "Unknown Car"; // Return "Unknown Car" if no match is found
    }
}

std::vector<Driver> generateDrivers(const std::string& carType) {
    std::vector<Driver> drivers = {
        {"Ali Ahmed", carType, 0, "Arrives in 20 minutes"},
        {"Amjad Khan", carType, 0, "Arrives in 10 minutes"},
        {"Nasir Malik", carType, 0, "Arrives in 30 minutes"},
        {"Umer Farooq", carType, 0, "Arrives in 15 minutes"}
    };

    // Assign random fares (example: Rs. 3000 to Rs. 5000)
    std::srand(std::time(0));
    for (auto& driver : drivers) {
        driver.fare = 3000 + (std::rand() % 2001); // Random fare between Rs. 3000 and Rs. 5000
    }

    // Shuffle drivers for randomness
    std::random_shuffle(drivers.begin(), drivers.end());
    return drivers;
}

void driverSelection(sf::RenderWindow& window, sf::Font& font, const std::string& pickupLocation, const std::string& dropoffLocation, const std::string& carType) {
    // Load background image
    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("menu_background.jpg")) {
        std::cerr << "Error loading background image!" << std::endl;
        return;
    }
    sf::Sprite backgroundSprite(backgroundTexture);

    // Generate drivers based on the selected car type
    std::vector<Driver> drivers = generateDrivers(carType);

    // Prepare for displaying drivers and their details
    std::vector<sf::RectangleShape> driverBoxes;
    std::vector<sf::Text> driverTexts;

    float x = 50, y = 150;
    for (const auto& driver : drivers) {
        sf::RectangleShape box(sf::Vector2f(400, 100));
        box.setPosition(x, y);
        box.setFillColor(sf::Color::White);
        box.setOutlineColor(sf::Color::Blue);
        box.setOutlineThickness(2);

        // Display text including only driver name and fare (no car name)
        std::string displayText = driver.name + "\nFare: Rs. " + std::to_string(driver.fare);
        sf::Text text(displayText, font, 20);
        text.setFillColor(sf::Color::Black);
        text.setPosition(x + 20, y + 20);

        driverBoxes.push_back(box);
        driverTexts.push_back(text);

        y += 150;  // Space for the next box
    }

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    for (size_t i = 0; i < driverBoxes.size(); ++i) {
                        if (driverBoxes[i].getGlobalBounds().contains(sf::Vector2f(event.mouseButton.x, event.mouseButton.y))) {
                            // Update currentBooking with selected driver
                            currentBooking.driver = drivers[i];  // Assign selected driver to currentBooking
                            currentBooking.pickupLocation = pickupLocation;  // Assign pickup location
                            currentBooking.dropoffLocation = dropoffLocation;  // Assign dropoff location
                            currentBooking.bookingTime = "Now";  // You can set the actual time here
                            std::cout << "Selected Driver: " << currentBooking.driver.name << " - Fare: Rs. " << currentBooking.driver.fare << std::endl;

                            // Save only the driver name to the file (no car name)
                            std::ofstream outputFile("selected_car.txt", std::ios::app);  // Open in append mode
                            if (outputFile.is_open()) {
                                std::string driverDetails = "Driver: " + currentBooking.driver.name + "\n";
                                outputFile << driverDetails << "\n";
                                outputFile.close();  // Close the file after writing
                                std::cout << "Driver information saved to file." << std::endl;
                            }
                            else {
                                std::cerr << "Error opening file for writing!" << std::endl;
                            }

                            // Proceed to payment
                            paymentMethod(window, font, "Rs. " + std::to_string(currentBooking.driver.fare), pickupLocation, dropoffLocation);
                            return;  // Exit driver selection after payment
                        }
                    }
                }
            }
        }

        // Render window
        window.clear(sf::Color::White);

        // Draw the background image
        window.draw(backgroundSprite);

        sf::Text title("Select Your Driver (with fare):", font, 30);
        title.setFillColor(sf::Color::White);
        title.setPosition(50, 50);
        window.draw(title);

        // Draw driver options
        for (size_t i = 0; i < driverBoxes.size(); ++i) {
            window.draw(driverBoxes[i]);
            window.draw(driverTexts[i]);
        }

        window.display();
    }
}






void viewBooking(sf::RenderWindow& window, sf::Font& font) {
    // Load background texture
    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("menu_background.jpg")) {
        std::cerr << "Error loading background image!" << std::endl;
    }
    sf::Sprite backgroundSprite(backgroundTexture);

    sf::Text title("Booking Details", font, 40);
    title.setFillColor(sf::Color::White);
    title.setOutlineThickness(2);
    title.setOutlineColor(sf::Color::Black);
    title.setPosition(230, 30);

    // Read data from the "selected_car.txt" file
    std::ifstream bookingFile("selected_car.txt");
    std::string carType, pickupLocation, dropoffLocation, fare, driverName, userName, userMobile;

    if (bookingFile.is_open()) {
        std::getline(bookingFile, carType);         // Read car type (e.g. "Mini Car")
        std::getline(bookingFile, pickupLocation);   // Read pickup location
        std::getline(bookingFile, dropoffLocation);  // Read dropoff location
        std::getline(bookingFile, fare);             // Read fare
        std::getline(bookingFile, driverName);       // Read driver details
        std::getline(bookingFile, userName);         // Read user name
        std::getline(bookingFile, userMobile);       // Read user mobile
        bookingFile.close();
    }
    else {
        std::cerr << "Unable to open the selected_car.txt file." << std::endl;
    }

    // If driver mobile number is empty, set default
    if (userMobile.empty()) {
        userMobile = "03135101968"; // Default driver mobile number
    }

    // Generate random arrival time between 5 and 30 minutes
    std::srand(static_cast<unsigned>(std::time(0))); // Seed random generator
    int randomArrivalTime = (std::rand() % 26) + 5; // Random time between 5 and 30 minutes

    // Append arrival time to the file
    std::ofstream bookingFileOut("selected_car.txt", std::ios::app);
    if (bookingFileOut.is_open()) {
        bookingFileOut << "Arrival Time: " << randomArrivalTime << " minutes" << std::endl;
        bookingFileOut.close();
    }
    else {
        std::cerr << "Unable to open the selected_car.txt file for writing." << std::endl;
    }

    // Car names based on car type
    std::vector<std::string> miniCars = { "Suzuki Alto", "Suzuki Cultus", "WagonR" };
    std::vector<std::string> sedans = { "Toyota Grande", "Honda City", "Toyota Corolla" };
    std::vector<std::string> suvs = { "Honda BRV", "Kia Sportage", "Fortuner" };

    std::string selectedCar;

    // Randomly pick a car based on the car type
    if (carType == "Mini Car") {
        selectedCar = miniCars[std::rand() % miniCars.size()];
    }
    else if (carType == "Sedan") {
        selectedCar = sedans[std::rand() % sedans.size()];
    }
    else if (carType == "SUV") {
        selectedCar = suvs[std::rand() % suvs.size()];
    }

    // Create text objects for booking details
    sf::Text driverText("Driver: " + driverName, font, 25);
    driverText.setPosition(50, 100);
    driverText.setFillColor(sf::Color::White);

    sf::Text carText("Car: " + selectedCar, font, 25); // Selected car from list
    carText.setPosition(50, 140);
    carText.setFillColor(sf::Color::White);

    sf::Text pickupText(pickupLocation, font, 25); // Changed label to just "Pickup"
    pickupText.setPosition(50, 180);
    pickupText.setFillColor(sf::Color::White);

    sf::Text dropoffText(dropoffLocation, font, 25); // Changed label to just "Drop-off"
    dropoffText.setPosition(50, 220);
    dropoffText.setFillColor(sf::Color::White);

    sf::Text fareText("Fare: Rs. " + fare, font, 25);
    fareText.setPosition(50, 260);
    fareText.setFillColor(sf::Color::White);

    sf::Text driverMobileText("Driver Mobile: " + userMobile, font, 25); // Display driver mobile
    driverMobileText.setPosition(50, 300);
    driverMobileText.setFillColor(sf::Color::White);

    sf::Text arrivalTimeText("Arrival Time: " + std::to_string(randomArrivalTime) + " minutes", font, 25);
    arrivalTimeText.setPosition(50, 340);
    arrivalTimeText.setFillColor(sf::Color::White);

    sf::Text startRideOption("Press 'Space' to Start Ride", font, 30);
    startRideOption.setFillColor(sf::Color::White);
    startRideOption.setPosition(50, 380);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape) {
                    return;
                }

                // Debugging space key event
                if (event.key.code == sf::Keyboard::Space) {
                    std::cout << "Space key pressed, proceeding to start ride..." << std::endl;
                    startRide(window, font, selectedCar);  // Trigger startRide function
                    return;
                }
            }
        }

        window.clear();
        window.draw(backgroundSprite);
        window.draw(title);
        window.draw(driverText);
        window.draw(carText);
        window.draw(pickupText);  // Display pickup location
        window.draw(dropoffText); // Display drop-off location
        window.draw(fareText);
        window.draw(driverMobileText);  // Display driver mobile
        window.draw(arrivalTimeText);   // Display arrival time
        window.draw(startRideOption);
        window.display();
    }
}void startRide(sf::RenderWindow& window, sf::Font& font, const std::string& selectedCar) {
    currentBooking.rideStarted = true;  // Mark the ride as started

    // Load the background image
    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("menu_background.jpg")) {
        std::cerr << "Error loading background image!" << std::endl;
        return;
    }
    sf::Sprite background(backgroundTexture);

    std::string driverPhoneNumber = currentBooking.driver.phoneNumber;
    if (driverPhoneNumber.empty()) {
        driverPhoneNumber = "03135101968";  // Default phone number
    }

    // Display "Ride Started" message
    sf::Text startMessage(
        "Ride Started! Driver is on the way.\nDriver: " + currentBooking.driver.name +
        "\nCar: " + selectedCar +
        "\nPhone: " + driverPhoneNumber +
        "\n\nPress SPACE to complete the ride.", font, 25);
    startMessage.setPosition(50, 50);
    startMessage.setFillColor(sf::Color::White);
    startMessage.setOutlineColor(sf::Color::Black);  // Border color
    startMessage.setOutlineThickness(2);  // Border thickness

    sf::Event event;

    // Wait for 'Space' key to simulate ride completion
    while (window.isOpen()) {
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Space) {
                currentBooking.rideCompleted = true;  // Mark the ride as completed
                break;
            }
        }

        window.clear();
        window.draw(background);  // Draw the background image
        window.draw(startMessage);  // Draw the start message
        window.display();

        if (currentBooking.rideCompleted) {
            break;  // Exit loop after marking the ride as completed
        }
    }

    // Save ride details to the file
    std::ofstream bookingFile("selected_car.txt", std::ios::app);  // Append mode
    if (bookingFile.is_open()) {
        bookingFile << "Ride Status: Completed\n";
        bookingFile << "Driver Name: " << currentBooking.driver.name << "\n";
        bookingFile << "Driver Car: " << selectedCar << "\n";  // Store the correct car name
        bookingFile << "Driver Phone: " << driverPhoneNumber << "\n";  // Store the phone number
        bookingFile.close();
    }

    // Display ride completion message
    sf::Text arrivalMessage(
        "Ride Completed!\nReached the destination.\nPlease rate the driver (1-5).", font, 25);
    arrivalMessage.setPosition(50, 50);
    arrivalMessage.setFillColor(sf::Color::White);
    arrivalMessage.setOutlineColor(sf::Color::Black);  // Border color
    arrivalMessage.setOutlineThickness(2);  // Border thickness

    int rating = 0;  // Initialize rating

    // Handle rating input
    while (window.isOpen()) {
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }
            if (event.type == sf::Event::KeyPressed) {
                // Handle rating input (1 to 5)
                if (event.key.code == sf::Keyboard::Num1) rating = 1;
                if (event.key.code == sf::Keyboard::Num2) rating = 2;
                if (event.key.code == sf::Keyboard::Num3) rating = 3;
                if (event.key.code == sf::Keyboard::Num4) rating = 4;
                if (event.key.code == sf::Keyboard::Num5) rating = 5;

                // If a valid rating is given, save it and display stars
                if (rating >= 1 && rating <= 5) {
                    currentBooking.rating = rating;

                    // Save rating to file
                    std::ofstream ratingFile("selected_car.txt", std::ios::app);  // Append mode
                    if (ratingFile.is_open()) {
                        ratingFile << "Rating: " << rating << "/5\n";
                        ratingFile.close();
                    }
                    else {
                        std::cerr << "Unable to open the selected_car.txt file to save rating." << std::endl;
                    }

                    // Debugging: print rating
                    std::cout << "Rating: " << rating << std::endl;

                    // Handle rating display using '*' symbol
                    sf::Text ratingText("", font, 25);  // Create an empty text object for displaying stars
                    ratingText.setPosition(50, 200);  // Position of the rating text
                    ratingText.setFillColor(sf::Color::White);

                    // Create a string with the number of stars (using '*' symbol)
                    std::string starRating = "";
                    for (int i = 0; i < rating; ++i) {
                        starRating += "*";  // Add a full star
                    }

                    // Display empty stars for the remaining part of the rating
                    for (int i = rating; i < 5; ++i) {
                        starRating += " ";  // Add a space for the empty star
                    }

                    ratingText.setString("Rating: " + starRating);  // Set the rating text

                    // Draw the rating text
                    window.clear();
                    window.draw(background);  // Draw the background image
                    window.draw(arrivalMessage);  // Draw the arrival message
                    window.draw(ratingText);  // Draw the rating text with '*' symbols
                    window.display();

                    // Wait for 3 seconds before transitioning to the main menu
                    sf::sleep(sf::seconds(3));
                    mainMenu(window, font);  // Transition to the main menu
                    return;
                }
            }
        }

        window.clear();
        window.draw(background);  // Draw the background image
        window.draw(arrivalMessage);  // Draw the arrival message
        window.display();
    }
}





// Function for the welcome screen with background image
void welcomeWindow(sf::RenderWindow& window, sf::Font& font) {
    // Create the text object for "Easy Ride"
    sf::Text welcomeText("Easy Ride", font, 5);  // Start with font size 5
    welcomeText.setPosition(220, 250);  // Fixed position of the text
    welcomeText.setFillColor(sf::Color::Blue);

    // Clock to control the timing of the animation
    sf::Clock clock;

    // Animation parameters
    float targetSize = 80.0f;  // Final text size
    float sizeIncreaseSpeed = 20.f; // Speed of text size increase
    float currentSize = 30.0f; // Initial size

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // Clear the window with a white background
        window.clear(sf::Color::White);

        // Increase the text size over time
        float elapsedTime = clock.getElapsedTime().asSeconds();
        currentSize = 30.0f + elapsedTime * sizeIncreaseSpeed; // Gradually increase size

        // Make sure the text size does not exceed the target size
        if (currentSize > targetSize) {
            currentSize = targetSize; // Limit to the maximum size
        }

        // Set the current text size
        welcomeText.setCharacterSize(static_cast<unsigned int>(currentSize));

        // Draw the text
        window.draw(welcomeText);

        // Display everything on the window
        window.display();

        // Transition to mainMenu after the animation completes
        if (currentSize >= targetSize) {
            // Call the main menu function after the animation finishes
            mainMenu(window, font);
            break; // Exit the welcome window loop
        }
    }
}



// Function to handle car type selection



void selectCarType(sf::RenderWindow& window, sf::Font& font) {
    // Load background image
    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("menu_background.jpg")) {
        std::cerr << "Error loading background image!" << std::endl;
        return;
    }
    sf::Sprite backgroundSprite(backgroundTexture);

    // Create invisible buttons with reduced size and positions
    sf::RectangleShape button1 = createButton(160, 150, 250, 50, "", font);
    sf::RectangleShape button2 = createButton(160, 250, 250, 50, "", font);
    sf::RectangleShape button3 = createButton(160, 350, 250, 50, "", font);

    // Create the button text
    sf::Text button1Text("Mini Car", font, 30);
    button1Text.setFillColor(sf::Color::White);
    button1Text.setPosition(170, 160);

    sf::Text button2Text("Sedan", font, 30);
    button2Text.setFillColor(sf::Color::White);
    button2Text.setPosition(170, 260);

    sf::Text button3Text("SUV", font, 30);
    button3Text.setFillColor(sf::Color::White);
    button3Text.setPosition(170, 360);

    // Create and display title text
    sf::Text titleText("Select Car Type:", font, 40); // Increased font size for title
    titleText.setFillColor(sf::Color::White);
    titleText.setPosition(100, 50); // Positioned at the top of the screen

    std::string selectedCar = "";

    // Set initial fill color for buttons (invisible)
    button1.setFillColor(sf::Color::Transparent);
    button2.setFillColor(sf::Color::Transparent);
    button3.setFillColor(sf::Color::Transparent);

    // Set the outline color and thickness for better visibility (for invisible buttons)
    button1.setOutlineColor(sf::Color::White);
    button1.setOutlineThickness(2);
    button2.setOutlineColor(sf::Color::White);
    button2.setOutlineThickness(2);
    button3.setOutlineColor(sf::Color::White);
    button3.setOutlineThickness(2);

    std::string cartype1;
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    if (button1.getGlobalBounds().contains(sf::Vector2f(event.mouseButton.x, event.mouseButton.y))) {
                        selectedCar = "Mini Car";
                        std::cout << "Selected Car: " << selectedCar << std::endl;
                        cartype1 = selectedCar;
                    }
                    else if (button2.getGlobalBounds().contains(sf::Vector2f(event.mouseButton.x, event.mouseButton.y))) {
                        selectedCar = "Sedan";
                        std::cout << "Selected Car: " << selectedCar << std::endl;
                        cartype1 = selectedCar;
                    }
                    else if (button3.getGlobalBounds().contains(sf::Vector2f(event.mouseButton.x, event.mouseButton.y))) {
                        selectedCar = "SUV";
                        std::cout << "Selected Car: " << selectedCar << std::endl;
                        cartype1 = selectedCar;
                    }

                    // After selecting a car, store the selection to a file
                    if (!cartype1.empty()) {
                        std::ofstream outputFile("selected_car.txt");
                        if (outputFile.is_open()) {
                            outputFile << cartype1;  // Write selected car to the file
                            outputFile.close();  // Close the file after writing
                            std::cout << "Car type saved to file: " << cartype1 << std::endl;
                        }
                        else {
                            std::cerr << "Error opening file for writing!" << std::endl;
                        }

                        handleRouteSearch(window, font); // Proceed to route search
                        return; // Exit the car selection screen
                    }
                }
            }
        }

        // Get the mouse position and check for hover effect
        sf::Vector2i mousePosition = sf::Mouse::getPosition(window);

        // Apply hover effect by adjusting button color transparency
        if (button1.getGlobalBounds().contains(sf::Vector2f(mousePosition))) {
            button1.setFillColor(sf::Color(0, 0, 255, 128)); // Blue with some transparency
        }
        else {
            button1.setFillColor(sf::Color::Transparent);
        }

        if (button2.getGlobalBounds().contains(sf::Vector2f(mousePosition))) {
            button2.setFillColor(sf::Color(0, 0, 255, 128)); // Blue with some transparency
        }
        else {
            button2.setFillColor(sf::Color::Transparent);
        }

        if (button3.getGlobalBounds().contains(sf::Vector2f(mousePosition))) {
            button3.setFillColor(sf::Color(0, 0, 255, 128)); // Blue with some transparency
        }
        else {
            button3.setFillColor(sf::Color::Transparent);
        }

        window.clear(sf::Color::White);

        // Draw the background image first
        window.draw(backgroundSprite);

        // Draw the title and buttons with text
        window.draw(titleText);
        window.draw(button1);
        window.draw(button2);
        window.draw(button3);
        window.draw(button1Text);
        window.draw(button2Text);
        window.draw(button3Text);

        // Display selected car
        if (!selectedCar.empty()) {
            sf::Text selectedCarText("You selected: " + selectedCar, font, 30);
            selectedCarText.setFillColor(sf::Color::Black);
            selectedCarText.setPosition(250, 450);
            window.draw(selectedCarText);
        }

        window.display();
    }
}






// Function to create a text input field
sf::RectangleShape createInputBox(float x, float y, float width, float height) {
    sf::RectangleShape inputBox(sf::Vector2f(width, height));
    inputBox.setPosition(static_cast<float>(x), static_cast<float>(y));
    inputBox.setFillColor(sf::Color::White);
    inputBox.setOutlineColor(sf::Color::Black);
    inputBox.setOutlineThickness(2);
    return inputBox;
}



// Utility function to convert a string to lowercase
std::string toLowerCase(const std::string& str) {
    std::string lowerStr = str;
    std::transform(lowerStr.begin(), lowerStr.end(), lowerStr.begin(), ::tolower);
    return lowerStr;
}



void handleRouteSearch(sf::RenderWindow& window, sf::Font& font) {
    // Load background image
    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("route_background.jpg")) {
        std::cerr << "Error loading background image!" << std::endl;
        return;
    }

    sf::Sprite backgroundSprite(backgroundTexture);

    std::vector<std::string> dropoffCities = {
        "Lahore", "Rawalpindi", "Faisalabad", "Multan", "Gujranwala", "Sialkot",
        "Bahawalpur", "Gujrat", "Sargodha", "Sheikhupura", "Jhelum",
        "Chakwal", "Kasur", "Mandi Bahauddin", "Okara", "Sahiwal",
        "Narowal", "Vehari", "Rahim Yar Khan", "Khanewal", "Dera Ghazi Khan",
        "Muzaffargarh", "Toba Tek Singh", "Bhakkar", "Jhang", "Pakpattan",
        "Chiniot", "Lodhran", "Attock", "Hafizabad", "Khushab", "Layyah"
    };

    std::string pickupLocation = "";
    std::string dropoffLocation = "";
    std::string dropoffInput = ""; // User input for dropoff city
    std::string fare = ""; // Calculated fare
    bool enteringPickup = true; // Track whether user is selecting pickup location

    // Input boxes
    sf::RectangleShape pickupInputBox = createInputBox(20, 100, 400, 50);
    sf::RectangleShape dropoffInputBox = createInputBox(20, 200, 400, 50);

    // Text for pickup and dropoff
    sf::Text pickupText("Select Pickup Location:", font, 30);
    pickupText.setFillColor(sf::Color::Black);
    pickupText.setPosition(20, 60);

    sf::Text dropoffText("Enter Dropoff Location:", font, 30);
    dropoffText.setFillColor(sf::Color::Black);
    dropoffText.setPosition(20, 160);

    // Buttons for predefined pickup locations
    sf::RectangleShape buttonIslamabad(sf::Vector2f(300, 50)); // Set button size
    buttonIslamabad.setPosition(250, 150);
    buttonIslamabad.setFillColor(sf::Color::Transparent);

    sf::RectangleShape buttonRawalpindi(sf::Vector2f(300, 50)); // Set button size
    buttonRawalpindi.setPosition(250, 250);
    buttonRawalpindi.setFillColor(sf::Color::Transparent);

    sf::Text buttonIslamabadText("Islamabad", font, 30);
    buttonIslamabadText.setFillColor(sf::Color::White);
    buttonIslamabadText.setPosition(350, 160);

    sf::Text buttonRawalpindiText("Rawalpindi", font, 30);
    buttonRawalpindiText.setFillColor(sf::Color::White);
    buttonRawalpindiText.setPosition(350, 260);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            // Handle text input for dropoff location
            if (event.type == sf::Event::TextEntered && !enteringPickup) {
                char enteredChar = static_cast<char>(event.text.unicode);
                if (std::isalnum(enteredChar)) {
                    dropoffInput += enteredChar;
                }
                else if (enteredChar == '\b' && !dropoffInput.empty()) { // Handle backspace
                    dropoffInput.pop_back();
                }
            }

            // Handle mouse button press
            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    // Check if the mouse click is inside the Islamabad button
                    if (buttonIslamabad.getGlobalBounds().contains(sf::Vector2f(event.mouseButton.x, event.mouseButton.y))) {
                        pickupLocation = "Islamabad";
                        enteringPickup = false;
                    }
                    // Check if the mouse click is inside the Rawalpindi button
                    else if (buttonRawalpindi.getGlobalBounds().contains(sf::Vector2f(event.mouseButton.x, event.mouseButton.y))) {
                        pickupLocation = "Rawalpindi";
                        enteringPickup = false;
                    }

                    // Check for dropoff city suggestions
                    if (!dropoffInput.empty() && !enteringPickup) {
                        float y = 260.0f; // Start drawing suggestions below the input box
                        for (const auto& city : dropoffCities) {
                            if (toLowerCase(city).find(toLowerCase(dropoffInput)) == 0) { // Case-insensitive match
                                sf::RectangleShape suggestionBox(sf::Vector2f(400, 50));
                                suggestionBox.setFillColor(sf::Color::Transparent);
                                suggestionBox.setPosition(20, y);

                                sf::Text suggestionText(city, font, 25);
                                suggestionText.setFillColor(sf::Color::White);
                                suggestionText.setPosition(30, y + 10);

                                if (suggestionBox.getGlobalBounds().contains(sf::Vector2f(event.mouseButton.x, event.mouseButton.y))) {
                                    dropoffLocation = city;
                                    dropoffInput = city; // Update input field

                                    // Calculate fare (example: Rs. 10 per km for distance 100-300 km)
                                    int distance = 100 + (rand() % 200);
                                    int fareAmount = distance * 10;
                                    fare = "Fare: Rs. " + std::to_string(fareAmount);
                                    break;
                                }

                                y += 60; // Space for the next suggestion
                            }
                        }
                    }
                }
            }
        }

        // Clear the window
        window.clear(sf::Color::White);

        // Draw the background image first
        window.draw(backgroundSprite);

        if (enteringPickup) {
            // Draw pickup city selection buttons
            window.draw(pickupText);
            window.draw(buttonIslamabad);
            window.draw(buttonRawalpindi);
            window.draw(buttonIslamabadText);
            window.draw(buttonRawalpindiText);
        }
        else {
            // Draw input boxes and texts for dropoff location
            window.draw(pickupText);
            sf::Text pickupLocationText(pickupLocation, font, 30);
            pickupLocationText.setFillColor(sf::Color::Black);
            pickupLocationText.setPosition(25, 105);
            window.draw(pickupLocationText);

            window.draw(dropoffText);
            window.draw(dropoffInputBox);

            sf::Text dropoffInputText(dropoffInput, font, 30);
            dropoffInputText.setFillColor(sf::Color::Black);
            dropoffInputText.setPosition(25, 205);
            window.draw(dropoffInputText);

            // Display suggestions for dropoff
            float y = 260.0f;
            for (const auto& city : dropoffCities) {
                if (toLowerCase(city).find(toLowerCase(dropoffInput)) == 0) {
                    sf::RectangleShape suggestionBox(sf::Vector2f(400, 50));
                    suggestionBox.setFillColor(sf::Color::Transparent);
                    suggestionBox.setPosition(20, y);

                    sf::Text suggestionText(city, font, 25);
                    suggestionText.setFillColor(sf::Color::White);
                    suggestionText.setPosition(30, y + 10);

                    window.draw(suggestionBox);
                    window.draw(suggestionText);

                    y += 60;
                }
            }

            // Display calculated fare
            if (!fare.empty()) {
                sf::Text fareText(fare, font, 30);
                fareText.setFillColor(sf::Color::White);
                fareText.setPosition(20, y + 50);
                window.draw(fareText);
            }
        }

        // Save the locations and fare to the file after both locations are selected
        if (!fare.empty() && !pickupLocation.empty() && !dropoffLocation.empty()) {
            // Open file to append the data
            std::ofstream outputFile("selected_car.txt", std::ios::app); // Open in append mode
            if (outputFile.is_open()) {
                outputFile << "\nPickup Location: " << pickupLocation << "\n";
                outputFile << "Dropoff Location: " << dropoffLocation << "\n";
                outputFile << fare << "\n";
                outputFile.close();  // Close the file after writing
                std::cout << "Locations and fare saved to file." << std::endl;
            }
            else {
                std::cerr << "Error opening file for writing!" << std::endl;
            }

            driverSelection(window, font, carType, pickupLocation, dropoffLocation);
            break; // Exit loop after payment
        }

        window.display();
    }
}





// Main menu function
void mainMenu(sf::RenderWindow& window, sf::Font& font) {
    // Load background texture
    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("menu_background.jpg")) {
        std::cerr << "Error loading background image!" << std::endl;
    }
    sf::Sprite backgroundSprite(backgroundTexture);

    // Define button sizes and positions
    float buttonWidth = 160.f;
    float buttonHeight = 50.f;
    float buttonSpacing = 25.f;

    // Start position for the first button
    float startX = 160.f;
    float startY = 160.f;

    // Create buttons with black outline and transparent fill
    sf::RectangleShape button1(sf::Vector2f(buttonWidth, buttonHeight));
    button1.setPosition(startX, startY);
    button1.setFillColor(sf::Color(0, 0, 0, 0)); // Fully transparent fill
    button1.setOutlineColor(sf::Color::White);   //  border
    button1.setOutlineThickness(3);

    sf::RectangleShape button2(sf::Vector2f(buttonWidth, buttonHeight));
    button2.setPosition(startX, startY + buttonHeight + buttonSpacing);
    button2.setFillColor(sf::Color(0, 0, 0, 0));
    button2.setOutlineColor(sf::Color::White);
    button2.setOutlineThickness(3);

    sf::RectangleShape button3(sf::Vector2f(buttonWidth, buttonHeight));
    button3.setPosition(startX, startY + 2 * (buttonHeight + buttonSpacing));
    button3.setFillColor(sf::Color(0, 0, 0, 0));
    button3.setOutlineColor(sf::Color::White);
    button3.setOutlineThickness(3);

    // Text for buttons
    sf::Text button1Text("Book a Car", font, 20);
    button1Text.setFillColor(sf::Color::White);
    button1Text.setPosition(
        button1.getPosition().x + (button1.getSize().x - button1Text.getLocalBounds().width) / 2,
        button1.getPosition().y + (button1.getSize().y - button1Text.getCharacterSize()) / 2 - 5
    );

    sf::Text button2Text("View Bookings", font, 20);
    button2Text.setFillColor(sf::Color::White);
    button2Text.setPosition(
        button2.getPosition().x + (button2.getSize().x - button2Text.getLocalBounds().width) / 2,
        button2.getPosition().y + (button2.getSize().y - button2Text.getCharacterSize()) / 2 - 5
    );

    sf::Text button3Text("Exit", font, 20);
    button3Text.setFillColor(sf::Color::White);
    button3Text.setPosition(
        button3.getPosition().x + (button3.getSize().x - button3Text.getLocalBounds().width) / 2,
        button3.getPosition().y + (button3.getSize().y - button3Text.getCharacterSize()) / 2 - 5
    );

    // Main loop
    while (window.isOpen()) {
        sf::Event event;
        sf::Vector2f mousePos(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y);

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                if (button1.getGlobalBounds().contains(mousePos)) {
                    selectCarType(window, font); // Go to car selection
                }
                else if (button2.getGlobalBounds().contains(mousePos)) {
                    viewBooking(window, font); // Show booking details
                }
                else if (button3.getGlobalBounds().contains(mousePos)) {
                    window.close(); // Exit application
                }
            }
        }

        // Hover effect
        if (button1.getGlobalBounds().contains(mousePos)) {
            button1.setFillColor(sf::Color(0, 0, 255, 128)); // Blue hover effect
        }
        else {
            button1.setFillColor(sf::Color(0, 0, 0, 0)); // Transparent
        }

        if (button2.getGlobalBounds().contains(mousePos)) {
            button2.setFillColor(sf::Color(0, 0, 255, 128)); // Blue hover effect
        }
        else {
            button2.setFillColor(sf::Color(0, 0, 0, 0)); // Transparent
        }

        if (button3.getGlobalBounds().contains(mousePos)) {
            button3.setFillColor(sf::Color(0, 0, 255, 128)); // Blue hover effect
        }
        else {
            button3.setFillColor(sf::Color(0, 0, 0, 0)); // Transparent
        }

        // Draw UI
        window.clear();
        window.draw(backgroundSprite);

        // Draw buttons and text
        window.draw(button1);
        window.draw(button1Text);
        window.draw(button2);
        window.draw(button2Text);
        window.draw(button3);
        window.draw(button3Text);

        window.display();
    }
}



int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "CAR BOOKING SYSTEM");

    // Load font
    sf::Font font;
    if (!font.loadFromFile("arial_bold.ttf")) {
        std::cerr << "Error loading font!" << std::endl;
        return -1;
    }

    // Welcome screen
    welcomeWindow(window, font);
    std::cout << "Starting the application..." << std::endl;
    // Main menu
    mainMenu(window, font);


    return 0;
}