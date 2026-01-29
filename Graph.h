#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <limits>
#include <sstream>

// Определение класса Graph для работы с графами
class Graph {
public:
    // Структура для представления вершины графа
    struct Vertex {
        int id; // Идентификатор вершины
        float x, y; // Координаты вершины
        sf::CircleShape circle; // Графическое представление вершины
        sf::Text text; // Текст, отображаемый на вершине
    };

    // Структура для представления ребра графа
    struct Edge {
        int from, to; // Индексы вершин, соединенных ребром
        float weight; // Вес ребра
        int direction; // Направление ребра (0 - нет направления, 1 - from->to, 2 - to->from, 3 - оба направления)
        sf::VertexArray line; // Линия, представляющая ребро
        sf::Text weightText; // Текст, отображаемый рядом с ребром (вес ребра)
    };

private:
    std::vector<Vertex> vertices; // Вектор вершин
    std::vector<Edge> edges; // Вектор рёбер
    std::vector<std::vector<float>> adjacencyMatrix; // Матрица смежности графа
    sf::Font font; // Шрифт для текста

    // Приватные методы
    void drawArrow(sf::RenderWindow& window, float startX, float startY, float endX, float endY, sf::Color color); // Рисование стрелки
    void updateAdjacencyMatrix(); // Обновление матрицы смежности
    std::vector<std::vector<float>> distanceMatrix; // Матрица расстояний для алгоритма Флойда-Уоршелла
    std::vector<std::vector<sf::Text>> distanceMatrixText; // Текстовая версия матрицы расстояний
    std::vector<std::vector<int>> predecessorMatrix; // Матрица предшественников для алгоритма Флойда-Уоршелла
    std::vector<std::vector<sf::Text>> predecessorMatrixText; // Текстовая версия матрицы предшественников
    bool matrixEditingMode = false; // Режим редактирования матрицы
    int selectedMatrixCellX = -1; // Выбранная ячейка по X
    int selectedMatrixCellY = -1; // Выбранная ячейка по Y
    std::string matrixCellInput; // Ввод для ячейки матрицы
    std::string currentInput; // Текущий ввод
    std::vector<std::vector<sf::Text>> adjacencyMatrixText; // Текст для отображения матрицы
public:
    Graph(); // Конструктор графа
    void addVertex(float x, float y, int value); // Добавление вершины
    void addEdge(int from, int to, float weight, int direction = 0); // Добавление ребра
    void draw(sf::RenderWindow& window); // Отрисовка графа
    void BFS(int start, sf::RenderWindow& window); // Обход в ширину
    void DFS(int start, sf::RenderWindow& window); // Обход в глубину
    void Dijkstra(int start, sf::RenderWindow& window); // Алгоритм Дейкстры
    void FloydWarshall(sf::RenderWindow& window); // Алгоритм Флойда-Уоршелла
    int getVertexAt(float x, float y) const; // Получение индекса вершины по координатам
    int getEdgeAt(float x, float y) const; // Получение индекса ребра по координатам
    void removeVertex(int vertex); // Удаление вершины
    void removeEdge(int edgeIndex); // Удаление ребра
    void updateEdgeWeight(int edgeIndex, float newWeight); // Обновление веса ребра
    void highlightEdgeBetween(int from, int to, sf::Color color); // Подсветка ребра между двумя вершинами
    void highlightVertex(int vertex, sf::Color color); // Подсветка вершины
    void highlightEdge(int edge, sf::Color color); // Подсветка ребра
    const Edge& getEdge(int index) const; // Получение ребра по индексу
    void drawStep(sf::RenderWindow& window); // Отрисовка шага алгоритма
    int getVertexCount() const; // Получение количества вершин
    bool isValidVertexIndex(int index) const; // Проверка валидности индекса вершины
    void drawPredecessorMatrix(sf::RenderWindow& window); // Отрисовка матрицы предшественников
    void updateDistanceMatrixText(const std::vector<std::vector<float>>& matrix); // Обновление текста матрицы расстояний
    void updatePredecessorMatrixText(const std::vector<std::vector<int>>& matrix); // Обновление текста матрицы предшественников
    void drawDistanceMatrix(sf::RenderWindow& window); // Отрисовка матрицы расстояний
    void drawAdjacencyMatrixEditor(sf::RenderWindow& window) const; // Отрисовка редактора матрицы смежности
    void syncMatrixToEdges(); // Синхронизация матрицы с рёбрами
    void updateAdjacencyMatrixText(); // Обновление текста матрицы смежности
    void toggleMatrixEditing(); // Переключение режима редактирования матрицы
    bool isMatrixEditing() const { return matrixEditingMode; } // Проверка, в режиме ли редактирования матрицы
    void selectMatrixCell(int x, int y); // Выбор ячейки матрицы
    void handleMatrixInput(sf::Event& event); // Обработка ввода для ячейки матрицы
};