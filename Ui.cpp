#include "UI.h"
#include <iostream>

UI::UI() {
    // Загрузка шрифта для текста
    if (!font.loadFromFile("C:/Users/Пользователь/source/repos/ProjectGraph/x64/Debug/arial.ttf")) {
        std::cerr << "Failed to load font!" << std::endl; // Вывод ошибки, если шрифт не загружен
    }

    // Настройка заголовка окна
    title.setFont(font); // Устанавливаем шрифт для заголовка
    title.setString("Graph Visualization"); // Устанавливаем текст заголовка
    title.setCharacterSize(30); // Размер шрифта заголовка
    title.setFillColor(sf::Color::Black); // Цвет текста заголовка
    title.setPosition(10, 10); // Позиция заголовка в окне

    // Настройка кнопок
    std::string buttonNames[] = { "Add Vertex", "Add Edge", "BFS", "DFS", "Dijkstra", "Floyd-Warshall", "Remove Vertex", "Remove Edge", "Update Weight", "Edit Matrix" };
    for (int i = 0; i < 10; ++i) {
        buttons[i].setSize(sf::Vector2f(150, 50)); // Устанавливаем размер кнопки
        buttons[i].setPosition(10, 70 + i * 60); // Устанавливаем позицию кнопки
        buttons[i].setFillColor(sf::Color::Cyan); // Цвет кнопки
        buttonLabels[i].setFont(font); // Устанавливаем шрифт для текста кнопки
        buttonLabels[i].setString(buttonNames[i]); // Устанавливаем текст кнопки
        buttonLabels[i].setCharacterSize(20); // Размер шрифта текста кнопки
        buttonLabels[i].setFillColor(sf::Color::Black); // Цвет текста кнопки
        buttonLabels[i].setPosition(20, 80 + i * 60); // Позиция текста кнопки
    }

    // Настройка поля ввода
    inputBox.setSize(sf::Vector2f(200, 40)); // Устанавливаем размер поля ввода
    inputBox.setPosition(10, 600); // Устанавливаем позицию поля ввода
    inputBox.setFillColor(sf::Color::White); // Цвет фона поля ввода
    inputBox.setOutlineThickness(2); // Толщина рамки поля ввода
    inputBox.setOutlineColor(sf::Color::Black); // Цвет рамки поля ввода
    inputText.setFont(font); // Устанавливаем шрифт для текста в поле ввода
    inputText.setCharacterSize(20); // Размер шрифта текста в поле ввода
    inputText.setFillColor(sf::Color::Black); // Цвет текста в поле ввода
    inputText.setPosition(15, 605); // Позиция текста в поле ввода

    // Настройка выпадающего списка для выбора направления ребра
    directionDropdown.background.setSize(sf::Vector2f(150, 30)); // Устанавливаем размер фона выпадающего списка
    directionDropdown.background.setPosition(10, 760); // Устанавливаем позицию фона выпадающего списка
    directionDropdown.background.setFillColor(sf::Color::White); // Цвет фона выпадающего списка
    directionDropdown.background.setOutlineThickness(1); // Толщина рамки выпадающего списка
    directionDropdown.background.setOutlineColor(sf::Color::Black); // Цвет рамки выпадающего списка
    directionDropdown.selectedText.setFont(font); // Устанавливаем шрифт для выбранного текста
    directionDropdown.selectedText.setCharacterSize(20); // Размер шрифта для выбранного текста
    directionDropdown.selectedText.setFillColor(sf::Color::Black); // Цвет выбранного текста
    directionDropdown.selectedText.setPosition(15, 765); // Позиция выбранного текста
    directionDropdown.options = { "No Direction", "From -> To", "To -> From", "Both Directions" }; // Опции для направления
    directionDropdown.selectedText.setString(directionDropdown.options[0]); // Устанавливаем начальное значение

    // Создаем текстовые элементы для каждой опции в выпадающем списке
    for (size_t i = 0; i < directionDropdown.options.size(); ++i) {
        sf::Text optionText; // Создаем текст для опции
        optionText.setFont(font); // Устанавливаем шрифт
        optionText.setString(directionDropdown.options[i]); // Устанавливаем текст опции
        optionText.setCharacterSize(20); // Устанавливаем размер шрифта для текста опции
        optionText.setFillColor(sf::Color::Black); // Устанавливаем цвет текста опции
        optionText.setPosition(15, 785 + i * 30); // Устанавливаем позицию текста опции в выпадающем списке
        directionDropdown.optionTexts.push_back(optionText); // Добавляем текст опции в список опций
    }

    // Настройка кнопки "Edit Matrix" (добавляем последней, индекс 9)
    buttons[9].setSize(sf::Vector2f(150, 50)); // Устанавливаем размер кнопки
    buttons[9].setPosition(10, 700); // Устанавливаем позицию кнопки под другими кнопками
    buttons[9].setFillColor(sf::Color::Cyan); // Цвет кнопки

    buttonLabels[9].setFont(font); // Устанавливаем шрифт для текста кнопки
    buttonLabels[9].setString("Edit Matrix"); // Устанавливаем текст кнопки
    buttonLabels[9].setCharacterSize(20); // Размер шрифта текста кнопки
    buttonLabels[9].setFillColor(sf::Color::Black); // Цвет текста кнопки
    buttonLabels[9].setPosition(20, 710); // Устанавливаем позицию текста кнопки
}

void UI::draw(sf::RenderWindow& window) {
    // Отрисовка заголовка
    window.draw(title); // Рисуем заголовок окна

    // Отрисовка кнопок
    for (int i = 0; i < 10; ++i) { // Проходим по всем кнопкам
        window.draw(buttons[i]); // Рисуем каждую кнопку
        window.draw(buttonLabels[i]); // Рисуем текст каждой кнопки
    }

    // Отрисовка поля ввода
    window.draw(inputBox); // Рисуем поле ввода
    window.draw(inputText); // Рисуем текст в поле ввода

    // Отрисовка выпадающего списка
    window.draw(directionDropdown.background); // Рисуем фон выпадающего списка
    window.draw(directionDropdown.selectedText); // Рисуем выбранный текст выпадающего списка

    // Отрисовка опций выпадающего списка, если он открыт
    if (directionDropdown.isOpen) {
        for (const auto& optionText : directionDropdown.optionTexts) { // Проходим по всем опциям
            window.draw(optionText); // Рисуем каждую опцию в открытом списке
        }
    }
}

void UI::handleEvent(const sf::Event& event, sf::RenderWindow& window) {
    // Обработка ввода текста
    if (event.type == sf::Event::TextEntered) {
        if (event.text.unicode == '\b' && !inputString.empty()) {
            inputString.pop_back(); // Удаление последнего символа из строки ввода
        }
        else if (event.text.unicode < 128 && event.text.unicode != '\r') {
            inputString += static_cast<char>(event.text.unicode); // Добавление символа к строке ввода
        }
        inputText.setString(inputString); // Обновление текста в поле ввода
    }

    // Обработка кликов мыши
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y)); // Получение позиции мыши

        // Проверка нажатия на выпадающий список
        if (directionDropdown.background.getGlobalBounds().contains(mousePos)) {
            directionDropdown.isOpen = !directionDropdown.isOpen; // Переключаем состояние выпадающего списка
        }

        // Проверка нажатия на опцию в открытом списке
        if (directionDropdown.isOpen) {
            for (size_t i = 0; i < directionDropdown.optionTexts.size(); ++i) {
                if (directionDropdown.optionTexts[i].getGlobalBounds().contains(mousePos)) {
                    directionDropdown.selectedIndex = i; // Устанавливаем выбранный индекс
                    directionDropdown.selectedText.setString(directionDropdown.options[i]); // Обновляем выбранный текст
                    directionDropdown.isOpen = false; // Закрываем выпадающий список
                    break; // Выход из цикла после выбора опции
                }
            }
        }
    }
}


std::string UI::getInput() const {
    return inputString; // Возвращает введённый текст из поля ввода
}

void UI::clearInput() {
    inputString.clear(); // Очищаем строку ввода
    inputText.setString(inputString); // Обновляем текст в поле ввода
}


bool UI::isButtonPressed(const std::string& buttonName, const sf::Event& event) const {
    // Проверяем, было ли событие нажатия кнопки мыши
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        // Проходим по всем кнопкам (в данном случае предполагается, что их 10)
        for (int i = 0; i < 10; ++i) {
            // Проверяем, совпадает ли имя кнопки с переданным именем и находится ли курсор мыши в пределах кнопки
            if (buttonLabels[i].getString() == buttonName && buttons[i].getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)) {
                return true; // Если кнопка нажата, возвращаем true
            }
        }
    }
    return false; // Если ни одна кнопка не нажата, возвращаем false
}

int UI::getSelectedDirection() const {
    return directionDropdown.selectedIndex; // Возвращает индекс выбранного направления из выпадающего списка
}