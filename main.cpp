#include <SFML/Graphics.hpp>
#include "Graph.h"
#include "UI.h"
#include <sstream>

int main() {
    // Создаем главное окно приложения с заданными размерами и заголовком
    sf::RenderWindow window(sf::VideoMode(1500, 900), "Graph Visualization");
    Graph graph; // Создаем объект графа
    UI ui; // Создаем объект пользовательского интерфейса

    // Перечисление для управления режимами работы приложения
    enum class Mode { None, AddVertex, AddEdge, UpdateWeight };
    Mode currentMode = Mode::None; // Начальный режим - ничего не выбрано
    int selectedVertex = -1; // Индекс выбранной вершины
    int selectedEdge = -1; // Индекс выбранного ребра

    // Основной цикл приложения
    while (window.isOpen()) {
        sf::Event event; // Переменная для хранения событий
        while (window.pollEvent(event)) { // Обработка событий окна
            if (event.type == sf::Event::Closed) {
                window.close(); // Закрытие окна при получении события закрытия
            }

            // 1. Обработка ввода для матрицы (приоритет)
            if (graph.isMatrixEditing()) {
                graph.handleMatrixInput(event); // Обработка ввода, если редактируется матрица
            }
            // 2. Обычная обработка UI, если не редактируем матрицу
            else {
                ui.handleEvent(event, window); // Обработка событий пользовательского интерфейса
            }

            // 3. Обработка кликов по матрице
            if (graph.isMatrixEditing() &&
                event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left)
            {
                // Получаем позицию мыши в мировых координатах
                sf::Vector2f mousePos = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
                // Определяем границы редактора матрицы
                const float startX = 960 - 10;
                const float startY = 100 - 10;
                const float endX = startX + graph.getVertexCount() * 60 + 20;
                const float endY = startY + graph.getVertexCount() * 30 + 20;

                // Проверяем, находится ли клик внутри границ редактора матрицы
                if (mousePos.x >= startX && mousePos.x <= endX &&
                    mousePos.y >= startY && mousePos.y <= endY)
                {
                    // Точный расчет индексов ячейки матрицы
                    const float matrixStartX = 960.0f;
                    const float matrixStartY = 100.0f;
                    const float cellWidth = 60.0f;
                    const float cellHeight = 30.0f;
                    int cellY = static_cast<int>((mousePos.x - matrixStartX) / cellWidth);
                    int cellX = static_cast<int>((mousePos.y - matrixStartY) / cellHeight);

                    // Проверяем, что индексы ячейки находятся в допустимых пределах
                    if (cellX >= 0 && cellY >= 0 &&
                        cellX < graph.getVertexCount() &&
                        cellY < graph.getVertexCount())
                    {
                        graph.selectMatrixCell(cellX, cellY); // Выбор ячейки матрицы
                    }
                }
            }

            // 4. Обработка кликов по графу
            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left)
            {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window); // Получаем позицию мыши в пикселях
                sf::Vector2f worldPos = window.mapPixelToCoords(mousePos); // Преобразуем в мировые координаты

                // Сброс предыдущих выделений
                if (selectedVertex != -1) graph.highlightVertex(selectedVertex, sf::Color::Green);
                if (selectedEdge != -1) graph.highlightEdge(selectedEdge, sf::Color::Black);

                // Получаем, какая вершина или ребро было нажато
                int clickedVertex = graph.getVertexAt(worldPos.x, worldPos.y);
                int clickedEdge = graph.getEdgeAt(worldPos.x, worldPos.y);

                // Обработка в зависимости от текущего режима
                switch (currentMode) {
                case Mode::AddVertex: {
                    std::string input = ui.getInput(); // Получаем ввод от пользователя
                    int value = graph.getVertexCount(); // Получаем текущее количество вершин в графе
                    if (!input.empty()) {
                        try {
                            value = std::stoi(input); // Пробуем преобразовать ввод в число
                        }
                        catch (...) {
                            std::cerr << "Invalid vertex ID! Using auto-increment\n"; // Обработка некорректного ввода
                        }
                    }
                    graph.addVertex(worldPos.x, worldPos.y, value); // Добавляем вершину в граф по координатам мыши
                    ui.clearInput(); // Очищаем ввод пользователя
                    currentMode = Mode::None; // Возвращаемся к обычному режиму
                    break;
                }
                case Mode::AddEdge: { // Режим добавления ребра
                    if (clickedVertex != -1) { // Проверяем, была ли нажата вершина
                        if (selectedVertex == -1) { // Если еще не выбрана вершина
                            selectedVertex = clickedVertex; // Выбираем вершину
                            graph.highlightVertex(selectedVertex, sf::Color::Yellow); // Подсвечиваем выбранную вершину
                        }
                        else {
                            if (selectedVertex != clickedVertex) { // Если выбрана другая вершина
                                float weight = 1.0f; // Устанавливаем вес ребра по умолчанию
                                std::string input = ui.getInput(); // Получаем ввод от пользователя
                                if (!input.empty()) {
                                    try {
                                        weight = std::stof(input); // Пробуем преобразовать ввод в число
                                    }
                                    catch (...) {}
                                }
                                graph.addEdge(selectedVertex, clickedVertex, weight, ui.getSelectedDirection()); // Добавляем ребро
                            }
                            selectedVertex = -1; // Сбрасываем выбор вершины
                            currentMode = Mode::None; // Возвращаемся к обычному режиму
                        }
                    }
                    break;
                }
                default: { // Обычное поведение, если не в режиме добавления
                    if (clickedVertex != -1) { // Если кликнули на вершину
                        selectedVertex = clickedVertex; // Выбираем вершину
                        selectedEdge = -1; // Сбрасываем выбор ребра
                        graph.highlightVertex(selectedVertex, sf::Color::Yellow); // Подсвечиваем выбранную вершину
                    }
                    else if (clickedEdge != -1) { // Если кликнули на ребро
                        selectedEdge = clickedEdge; // Выбираем ребро
                        selectedVertex = -1; // Сбрасываем выбор вершины
                        graph.highlightEdge(selectedEdge, sf::Color::Yellow); // Подсвечиваем выбранное ребро
                    }
                    break;
                }
                }
            }

            // 5. Обработка кнопок пользовательского интерфейса
            if (ui.isButtonPressed("Add Vertex", event)) currentMode = Mode::AddVertex; // Переключаемся в режим добавления вершины
            else if (ui.isButtonPressed("Add Edge", event)) currentMode = Mode::AddEdge; // Переключаемся в режим добавления ребра
            else if (ui.isButtonPressed("Remove Vertex", event)) { // Удаление выбранной вершины
                if (selectedVertex != -1) {
                    graph.removeVertex(selectedVertex); // Удаляем выбранную вершину
                    selectedVertex = -1; // Сбрасываем выбор вершины
                }
            }
            else if (ui.isButtonPressed("Remove Edge", event)) { // Удаление выбранного ребра
                if (selectedEdge != -1) {
                    graph.removeEdge(selectedEdge); // Удаляем выбранное ребро
                    selectedEdge = -1; // Сбрасываем выбор ребра
                }
            }
            else if (ui.isButtonPressed("Update Weight", event)) { // Обновление веса ребра
                if (selectedEdge != -1) {
                    std::string input = ui.getInput(); // Получаем ввод от пользователя
                    if (!input.empty()) {
                        try {
                            float newWeight = std::stof(input); // Пробуем преобразовать ввод в число
                            graph.updateEdgeWeight(selectedEdge, newWeight); // Обновляем вес ребра
                            ui.clearInput(); // Очищаем ввод пользователя
                            selectedEdge = -1; // Сбрасываем выбор ребра
                        }
                        catch (...) {}
                    }
                }
            }
            // Обработка алгоритмов графа
            else if (ui.isButtonPressed("BFS", event)) graph.BFS(0, window); // Запускаем поиск в ширину
            else if (ui.isButtonPressed("DFS", event))
                graph.DFS(0, window); // Запускаем поиск в глубину, начиная с вершины 0
            else if (ui.isButtonPressed("Dijkstra", event))
                graph.Dijkstra(0, window); // Запускаем алгоритм Дейкстры, начиная с вершины 0
            else if (ui.isButtonPressed("Floyd-Warshall", event))
                graph.FloydWarshall(window); // Запускаем алгоритм Флойда-Уоршала для нахождения кратчайших путей между всеми парами вершин
            else if (ui.isButtonPressed("Edit Matrix", event)) {
                graph.toggleMatrixEditing(); // Переключаем режим редактирования матрицы смежности
                graph.updateAdjacencyMatrixText(); // Обновляем текстовое представление матрицы смежности в интерфейсе
            }
            // Отрисовка
            window.clear(sf::Color::White); // Очищаем окно, устанавливая белый фон
            graph.draw(window); // Отрисовываем граф на экране
            if (graph.isMatrixEditing()) {
                graph.drawAdjacencyMatrixEditor(window); // Если режим редактирования включен, отрисовываем редактор матрицы смежности
            }
            ui.draw(window); // Отрисовываем пользовательский интерфейс
            window.display(); // Обновляем окно, чтобы отобразить все изменения
        }
    }
    return 0;
}
