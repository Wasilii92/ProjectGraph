#include <SFML/Graphics.hpp>
// Определение класса UI для работы с пользовательским интерфейсом
class UI {
public:
    UI(); // Конструктор UI
    void draw(sf::RenderWindow& window); // Отрисовка UI
    void handleEvent(const sf::Event& event, sf::RenderWindow& window); // Обработка событий
    std::string getInput() const; // Получение введенного текста
    void clearInput(); // Очистка введенного текста
    bool isButtonPressed(const std::string& buttonName, const sf::Event& event) const; // Проверка нажатия кнопки
    int getSelectedDirection() const; // Получение выбранного направления ребра

private:
    sf::Font font; // Шрифт для текста
    sf::Text title; // Заголовок окна
    sf::RectangleShape buttons[11]; // Кнопки UI
    sf::Text buttonLabels[11]; // Тексты на кнопках
    sf::RectangleShape inputBox; // Поле ввода
    sf::Text inputText; // Текст в поле ввода
    std::string inputString; // Строка ввода
    sf::RectangleShape matrixButton;
    sf::Text matrixButtonLabel;
    struct Dropdown {
        sf::RectangleShape background; // Фон выпадающего списка
        sf::Text selectedText; // Выбранный текст
        std::vector<std::string> options; // Опции выпадающего списка
        std::vector<sf::Text> optionTexts; // Тексты опций
        int selectedIndex = 0; // Индекс выбранной опции
        bool isOpen = false; // Открыт ли выпадающий список
    } directionDropdown; // Выпадающий список для выбора направления ребра
};
