#include "Graph.h"
const float INF = std::numeric_limits<float>::infinity(); // Определение константы бесконечности для графа

Graph::Graph() {
    // Загрузка шрифта для текста
    if (!font.loadFromFile("C:/Users/Пользователь/source/repos/ProjectGraph/x64/Debug/arial.ttf")) {
        std::cerr << "Failed to load font!" << std::endl; // Сообщение об ошибке, если шрифт не загружен
    }
    // Инициализация матрицы смежности
    adjacencyMatrix = {
        {0, INF, INF, INF},
        {INF, 0, INF, INF},
        {INF, INF, 0, INF},
        {INF, INF, INF, 0}
    };
    updateAdjacencyMatrixText(); // Обновление текста матрицы смежности
}

void Graph::addEdge(int from, int to, float weight, int direction) {
    // Проверка валидности индексов вершин
    if (!isValidVertexIndex(from) || !isValidVertexIndex(to)) {
        std::cerr << "Invalid vertex index!" << std::endl; // Сообщение об ошибке, если индекс вершины неверен
        return; // Выход из функции
    }
    // Нельзя добавлять ребро из вершины в саму себя
    if (from == to) {
        std::cerr << "Cannot add an edge from a vertex to itself!" << std::endl; // Сообщение об ошибке
        return; // Выход из функции
    }
    // Создание нового ребра
    Edge e;
    e.from = from; // Установка начальной вершины
    e.to = to; // Установка конечной вершины
    e.weight = weight; // Установка веса ребра
    e.direction = direction; // Установка направления ребра
    e.line = sf::VertexArray(sf::Lines, 2); // Создание линии для ребра
    e.line[0].position = sf::Vector2f(vertices[from].x, vertices[from].y); // Позиция начальной вершины
    e.line[1].position = sf::Vector2f(vertices[to].x, vertices[to].y); // Позиция конечной вершины
    e.line[0].color = sf::Color::Black; // Цвет начальной точки линии
    e.line[1].color = sf::Color::Black; // Цвет конечной точки линии
    // Настройка текста веса ребра
    e.weightText.setFont(font); // Установка шрифта для текста
    e.weightText.setString(std::to_string((int)weight)); // Установка текста с весом
    e.weightText.setCharacterSize(16); // Размер текста
    e.weightText.setFillColor(sf::Color::Red); // Цвет текста
    e.weightText.setPosition((vertices[from].x + vertices[to].x) / 2, (vertices[from].y + vertices[to].y) / 2); // Позиция текста
    edges.push_back(e); // Добавление ребра в вектор рёбер
    // Обновление матрицы смежности в зависимости от направления ребра
    if (direction == 0 || direction == 1 || direction == 3) {
        adjacencyMatrix[from][to] = weight; // Установка веса для направленного ребра
    }
    if (direction == 0 || direction == 2 || direction == 3) {
        adjacencyMatrix[to][from] = weight; // Установка веса для обратного ребра
    }
    std::cout << "Edge added: from " << from << " to " << to << " with direction " << direction << std::endl; // Вывод информации о добавленном ребре
}

void Graph::draw(sf::RenderWindow& window) {
    // Отрисовка всех рёбер
    for (const auto& edge : edges) {
        window.draw(edge.line); // Отрисовка линии ребра
        window.draw(edge.weightText); // Отрисовка текста с весом ребра
        sf::Color edgeColor = edge.line[0].color; // Получение цвета текущего ребра
        // Отрисовка стрелок в зависимости от направления ребра
        if (edge.direction == 1) { // Направление from -> to
            drawArrow(window, edge.line[0].position.x, edge.line[0].position.y, edge.line[1].position.x, edge.line[1].position.y, edgeColor);
        }
        else if (edge.direction == 2) { // Направление to -> from
            drawArrow(window, edge.line[1].position.x, edge.line[1].position.y, edge.line[0].position.x, edge.line[0].position.y, edgeColor); // Отрисовка стрелки в обратном направлении
        }
        else if (edge.direction == 3) { // Двунаправленное ребро
            drawArrow(window, edge.line[0].position.x, edge.line[0].position.y, edge.line[1].position.x, edge.line[1].position.y, edgeColor); // Отрисовка стрелки в одну сторону
            drawArrow(window, edge.line[1].position.x, edge.line[1].position.y, edge.line[0].position.x, edge.line[0].position.y, edgeColor); // Отрисовка стрелки в другую сторону
        }
    }
    // Отрисовка всех вершин
    for (const auto& vertex : vertices) {
        window.draw(vertex.circle); // Отрисовка круга вершины
        window.draw(vertex.text); // Отрисовка текста вершины
    }
    // Отрисовка матриц расстояний и предшественников
    drawDistanceMatrix(window); // Отрисовка матрицы расстояний
    drawPredecessorMatrix(window); // Отрисовка матрицы предшественников
}

void Graph::BFS(int start, sf::RenderWindow& window) {
    std::vector<bool> visited(vertices.size(), false); // Массив посещённых вершин
    std::queue<int> q; // Очередь для BFS
    q.push(start); // Добавление начальной вершины в очередь
    visited[start] = true; // Пометка начальной вершины как посещённой
    while (!q.empty()) { // Пока очередь не пуста
        int current = q.front(); // Получение текущей вершины
        q.pop(); // Удаление текущей вершины из очереди
        vertices[current].circle.setFillColor(sf::Color::Red); // Подсветка текущей вершины
        window.clear(sf::Color::White); // Очистка окна
        draw(window); // Отрисовка графа
        window.display(); // Обновление окна
        sf::sleep(sf::milliseconds(500)); // Пауза для анимации
        for (int i = 0; i < vertices.size(); ++i) { // Обход всех вершин
            if (adjacencyMatrix[current][i] != 0 && !visited[i]) { // Если есть непосещённая смежная вершина
                visited[i] = true; // Пометка смежной вершины как посещённой
                q.push(i); // Добавление смежной вершины в очередь
            }
        }
    }
}

void Graph::DFS(int start, sf::RenderWindow& window) {
    std::vector<bool> visited(vertices.size(), false); // Массив посещённых вершин
    std::stack<int> s; // Стек для DFS
    s.push(start); // Добавление начальной вершины в стек
    while (!s.empty()) { // Пока стек не пуст
        int current = s.top(); // Получение текущей вершины
        s.pop(); // Удаление текущей вершины из стека
        if (!visited[current]) { // Если текущая вершина не посещена
            visited[current] = true; // Пометка текущей вершины как посещённой
            vertices[current].circle.setFillColor(sf::Color::Blue); // Подсветка текущей вершины
            window.clear(sf::Color::White); // Очистка окна
            draw(window); // Отрисовка графа
            window.display(); // Обновление окна
            sf::sleep(sf::milliseconds(500)); // Пауза для анимации
            for (int i = vertices.size() - 1; i >= 0; --i) { // Обход смежных вершин в обратном порядке
                if (adjacencyMatrix[current][i] != 0 && !visited[i]) { // Если есть непосещённая смежная вершина
                    s.push(i); // Добавление смежной вершины в стек
                }
            }
        }
    }
}


void Graph::Dijkstra(int start, sf::RenderWindow& window) {
    std::vector<float> dist(vertices.size(), std::numeric_limits<float>::max()); // Массив расстояний до вершин
    std::vector<bool> visited(vertices.size(), false); // Массив посещённых вершин
    dist[start] = 0;
    for (int i = 0; i < vertices.size() - 1; ++i) {
        int u = -1;
        for (int j = 0; j < vertices.size(); ++j) {
            if (!visited[j] && (u == -1 || dist[j] < dist[u])) { // Поиск вершины с минимальным расстоянием
                u = j;
            }
        }
        visited[u] = true;
        vertices[u].circle.setFillColor(sf::Color::Yellow); // Подсветка текущей вершины
        window.clear(sf::Color::White); // Очистка окна
        draw(window); // Отрисовка графа
        window.display(); // Обновление окна
        sf::sleep(sf::milliseconds(500)); // Пауза для анимации
        for (int v = 0; v < vertices.size(); ++v) {
            if (adjacencyMatrix[u][v] != 0 && dist[u] + adjacencyMatrix[u][v] < dist[v]) { // Обновление расстояний
                dist[v] = dist[u] + adjacencyMatrix[u][v];
            }
        }
    }
}

void Graph::FloydWarshall(sf::RenderWindow& window) {
    const float INF = std::numeric_limits<float>::infinity(); // Константа бесконечности, используемая для обозначения отсутствия пути
    size_t n = vertices.size(); // Получаем количество вершин в графе
    std::vector<std::vector<float>> dist = adjacencyMatrix; // Инициализируем матрицу расстояний, копируя её из матрицы смежности
    std::vector<std::vector<int>> predecessor(n, std::vector<int>(n, -1)); // Инициализируем матрицу предшественников значениями -1

    // Инициализация матрицы предшественников
    for (size_t i = 0; i < n; ++i) { // Проходим по всем вершинам
        for (size_t j = 0; j < n; ++j) { // Проходим по всем вершинам для каждой вершины
            if (i != j && dist[i][j] != INF) { // Если это не сама вершина и существует путь
                predecessor[i][j] = i; // Устанавливаем предшественника для j как вершину i
            }
        }
    }

    // Основной цикл алгоритма Флойда-Уоршелла
    for (size_t k = 0; k < n; ++k) { // Проходим по всем вершинам как промежуточным
        highlightVertex(k, sf::Color::Cyan); // Подсвечиваем текущую вершину k
        updateDistanceMatrixText(dist); // Обновляем отображение матрицы расстояний
        updatePredecessorMatrixText(predecessor); // Обновляем отображение матрицы предшественников
        drawStep(window); // Отрисовываем текущий шаг алгоритма
        sf::sleep(sf::milliseconds(500)); // Пауза для анимации, чтобы пользователь мог увидеть изменения

        for (size_t i = 0; i < n; ++i) { // Проходим по всем вершинам i
            for (size_t j = 0; j < n; ++j) { // Проходим по всем вершинам j
                // Если путь через вершину k короче, чем текущий известный путь
                if (dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j]; // Обновляем расстояние до j через k
                    predecessor[i][j] = k; // Устанавливаем предшественника для j как вершину k
                    updateDistanceMatrixText(dist); // Обновляем отображение матрицы расстояний
                    updatePredecessorMatrixText(predecessor); // Обновляем отображение матрицы предшественников
                    drawStep(window); // Отрисовываем текущий шаг алгоритма
                    sf::sleep(sf::milliseconds(500)); // Пауза для анимации
                }
            }
        }
        highlightVertex(k, sf::Color::Green); // Сброс подсветки текущей вершины, изменяя цвет на зеленый
        drawStep(window); // Отрисовываем текущий шаг алгоритма после завершения работы с вершиной k
    }
}

int Graph::getVertexCount() const {
    return vertices.size(); // Возвращает количество вершин
}

int Graph::getVertexAt(float x, float y) const {
    // Поиск вершины по координатам (x, y)
    for (int i = 0; i < vertices.size(); ++i) { // Проходим по всем вершинам в графе
        float dx = vertices[i].x - x; // Вычисляем разницу по оси X между координатами вершины и заданными координатами
        float dy = vertices[i].y - y; // Вычисляем разницу по оси Y между координатами вершины и заданными координатами
        // Проверка попадания в круг вершины с радиусом 20
        if (dx * dx + dy * dy <= 20 * 20) { // Если квадрат расстояния меньше или равен квадрату радиуса (20)
            return i; // Возвращаем индекс найденной вершины
        }
    }
    return -1; // Если вершина не найдена, возвращаем -1
}

void Graph::addVertex(float x, float y, int value) {
    Vertex v; // Создаем новый объект вершины
    v.id = vertices.size(); // Устанавливаем идентификатор вершины как текущий размер вектора вершин
    v.x = x; // Устанавливаем координату X вершины
    v.y = y; // Устанавливаем координату Y вершины
    v.circle.setRadius(20); // Устанавливаем радиус круга, представляющего вершину
    v.circle.setPosition(x - 20, y - 20); // Устанавливаем позицию круга, чтобы центр совпадал с координатами (x, y)
    v.circle.setFillColor(sf::Color::Green); // Устанавливаем цвет круга на зеленый
    v.text.setFont(font); // Устанавливаем шрифт для текста, отображающего значение вершины
    v.text.setString(std::to_string(value)); // Устанавливаем строку текста как значение вершины
    v.text.setCharacterSize(20); // Устанавливаем размер шрифта текста
    v.text.setFillColor(sf::Color::Black); // Устанавливаем цвет текста на черный
    v.text.setPosition(x - 10, y - 15); // Устанавливаем позицию текста, чтобы он был по центру круга
    vertices.push_back(v); // Добавляем новую вершину в вектор вершин
    // Обновление матрицы смежности
    // Расширяем матрицу смежности
    size_t newSize = vertices.size(); // Получаем новый размер матрицы смежности
    adjacencyMatrix.resize(newSize); // Изменяем размер матрицы смежности
    for (auto& row : adjacencyMatrix) { // Проходим по каждой строке матрицы
        row.resize(newSize, INF); // Увеличиваем размер строки до нового размера и заполняем значениями INF
    }
    for (size_t i = 0; i < newSize; ++i) { // Устанавливаем расстояние до самой себя равным 0
        adjacencyMatrix[i][i] = 0;
    }
    std::cout << "Added vertex " << v.id << " at (" << x << ", " << y << ")" << std::endl; // Выводим сообщение о добавлении вершины
}

bool Graph::isValidVertexIndex(int index) const {
    return index >= 0 && index < vertices.size(); // Проверка валидности индекса вершины: он должен быть в пределах существующих индексов
}

void Graph::updateAdjacencyMatrix() {
    const float INF = std::numeric_limits<float>::infinity(); // Константа, представляющая бесконечность
    adjacencyMatrix.clear(); // Очищаем текущую матрицу смежности
    adjacencyMatrix.resize(vertices.size(), std::vector<float>(vertices.size(), INF)); // Инициализация матрицы бесконечностями

    // Заполнение диагонали матрицы нулями, так как расстояние от вершины до самой себя равно 0
    for (size_t i = 0; i < vertices.size(); ++i) {
        adjacencyMatrix[i][i] = 0; // Устанавливаем расстояние до самой себя равным 0
    }
    // Заполнение матрицы весами рёбер
    for (const auto& edge : edges) { // Проходим по всем рёбрам графа
        if (edge.direction == 1 || edge.direction == 3) { // Если направление от 'from' к 'to'
            adjacencyMatrix[edge.from][edge.to] = edge.weight; // Устанавливаем вес ребра в матрице
        }
        if (edge.direction == 2 || edge.direction == 3) { // Если направление от 'to' к 'from'
            adjacencyMatrix[edge.to][edge.from] = edge.weight; // Устанавливаем вес ребра в обратном направлении
        }
    }
}


void Graph::drawArrow(sf::RenderWindow& window, float startX, float startY, float endX, float endY, sf::Color color) {
    float arrowSize = 20.0f; // Размер стрелки
    float vertexRadius = 20.0f; // Радиус вершины, чтобы избежать наложения стрелки на вершину

    // Вектор направления от начальной точки (start) к конечной (end)
    float dx = endX - startX; // Разница по оси X
    float dy = endY - startY; // Разница по оси Y
    float length = sqrt(dx * dx + dy * dy); // Длина вектора направления

    // Нормализация вектора направления для получения единичного вектора
    dx /= length; // Нормализованный вектор по оси X
    dy /= length; // Нормализованный вектор по оси Y

    // Смещение конца стрелки на радиус вершины, чтобы стрелка не накладывалась на вершину
    float adjustedEndX = endX - dx * vertexRadius; // Новая координата X конца стрелки
    float adjustedEndY = endY - dy * vertexRadius; // Новая координата Y конца стрелки

    // Вычисление угла наклона линии стрелки
    float angle = atan2(dy, dx); // Угол в радианах

    // Создание стрелки как треугольника
    sf::ConvexShape arrow; // Создаем объект стрелки
    arrow.setPointCount(3); // Устанавливаем количество вершин треугольника (3)
    arrow.setPoint(0, sf::Vector2f(0, 0)); // Первая вершина (конец стрелки)
    arrow.setPoint(1, sf::Vector2f(-arrowSize, -arrowSize / 2)); // Вторая вершина (левая часть стрелки)
    arrow.setPoint(2, sf::Vector2f(-arrowSize, arrowSize / 2)); // Третья вершина (правая часть стрелки)

    // Позиция и поворот стрелки
    arrow.setPosition(adjustedEndX, adjustedEndY); // Устанавливаем позицию стрелки
    arrow.setRotation(angle * 180 / 3.14159f); // Преобразуем угол из радиан в градусы для поворота

    arrow.setFillColor(color); // Устанавливаем цвет стрелки
    // Отрисовка стрелки на окне
    window.draw(arrow); // Рисуем стрелку на переданном окне
}

void Graph::removeVertex(int vertex) {
    if (!isValidVertexIndex(vertex)) return; // Проверка валидности индекса вершины, если не валидный, выходим из функции
    // Удаление связанных рёбер, которые ссылаются на удаляемую вершину
    edges.erase(std::remove_if(edges.begin(), edges.end(), [vertex](const Edge& e) {
        return e.from == vertex || e.to == vertex; // Условие для удаления: если 'from' или 'to' равны удаляемой вершине
        }), edges.end()); // Удаляем рёбра из списка
    // Удаление самой вершины из вектора вершин
    vertices.erase(vertices.begin() + vertex); // Удаляем вершину по указанному индексу
    // Корректировка индексов оставшихся рёбер
    for (auto& e : edges) { // Проходим по всем рёбрам
        if (e.from > vertex) e.from--; // Если индекс 'from' больше удаляемой вершины, уменьшаем его на 1
        if (e.to > vertex) e.to--; // Если индекс 'to' больше удаляемой вершины, уменьшаем его на 1
    }
    updateAdjacencyMatrix(); // Обновление матрицы смежности после удаления вершины и рёбер
}


void Graph::removeEdge(int edgeIndex) {
    // Проверка валидности индекса ребра, если индекс вне допустимого диапазона, выходим из функции
    if (edgeIndex < 0 || edgeIndex >= edges.size()) return;
    // Удаление ребра по указанному индексу из вектора рёбер
    edges.erase(edges.begin() + edgeIndex);
    // Обновление матрицы смежности после удаления ребра
    updateAdjacencyMatrix();
}

void Graph::updateEdgeWeight(int edgeIndex, float newWeight) {
    // Проверка валидности индекса ребра, если индекс вне допустимого диапазона, выходим из функции
    if (edgeIndex < 0 || edgeIndex >= edges.size()) return;
    // Получаем ссылку на ребро по указанному индексу
    Edge& edge = edges[edgeIndex];
    // Обновление веса ребра на новый заданный вес
    edge.weight = newWeight;
    // Обновление текста, отображающего вес ребра, преобразуем вес в строку
    edge.weightText.setString(std::to_string((int)newWeight));
    // Обновление матрицы смежности после изменения веса ребра
    updateAdjacencyMatrix();
}

int Graph::getEdgeAt(float x, float y) const {
    const float threshold = 15.0f; // Порог для определения близости к ребру
    // Проходим по всем рёбрам графа
    for (size_t i = 0; i < edges.size(); ++i) {
        // Получаем начальную и конечную вершины ребра
        const Vertex& v1 = vertices[edges[i].from];
        const Vertex& v2 = vertices[edges[i].to];

        // Вычисляем вектор ребра
        float dx = v2.x - v1.x; // Разность координат по оси X
        float dy = v2.y - v1.y; // Разность координат по оси Y
        float lengthSq = dx * dx + dy * dy; // Длина ребра в квадрате

        // Игнорируем ребра с нулевой длиной (если обе вершины совпадают)
        if (lengthSq < 1e-6) continue;

        // Параметрическая проекция точки (x,y) на линию, заданную ребром
        float t = ((x - v1.x) * dx + (y - v1.y) * dy) / lengthSq;

        // Ограничиваем t в диапазоне [0, 1], чтобы находиться на отрезке
        t = std::max(0.0f, std::min(1.0f, t));

        // Вычисляем ближайшую точку на линии ребра
        float nearestX = v1.x + t * dx; // Координата X ближайшей точки
        float nearestY = v1.y + t * dy; // Координата Y ближайшей точки

        // Вычисляем квадрат расстояния до ближайшей точки на линии
        float distSq = (x - nearestX) * (x - nearestX) + (y - nearestY) * (y - nearestY);

        // Проверяем, находится ли точка (x, y) в пределах порога от ребра
        if (distSq <= threshold * threshold) return i; // Если да, возвращаем индекс ребра
    }
    return -1; // Если ни одно ребро не найдено, возвращаем -1
}

void Graph::highlightVertex(int vertex, sf::Color color) {
    // Проверка, является ли индекс вершины допустимым
    if (isValidVertexIndex(vertex)) {
        vertices[vertex].circle.setFillColor(color); // Подсветка вершины заданным цветом
    }
}

void Graph::highlightEdge(int edge, sf::Color color) {
    // Проверка валидности индекса ребра
    if (edge < 0 || edge >= edges.size()) return; // Если индекс вне допустимого диапазона, выходим из функции

    // Обновление цвета линии ребра
    edges[edge].line[0].color = color; // Устанавливаем цвет для начальной точки ребра
    edges[edge].line[1].color = color; // Устанавливаем цвет для конечной точки ребра
    edges[edge].weightText.setFillColor(color); // Обновление цвета текста, отображающего вес ребра
}

const Graph::Edge& Graph::getEdge(int index) const {
    // Проверка валидности индекса ребра
    if (index >= 0 && index < edges.size()) {
        return edges[index]; // Возврат ссылки на ребро по индексу
    }
    throw std::out_of_range("Invalid edge index"); // Исключение при неверном индексе
}

void Graph::highlightEdgeBetween(int from, int to, sf::Color color) {
    // Подсветка ребра между двумя вершинами
    for (size_t i = 0; i < edges.size(); ++i) {
        // Проверка, соответствует ли текущее ребро заданным вершинам
        if ((edges[i].from == from && edges[i].to == to) || (edges[i].from == to && edges[i].to == from)) {
            highlightEdge(i, color); // Подсветка ребра
        }
    }
}

void Graph::drawStep(sf::RenderWindow& window) {
    window.clear(sf::Color::White); // Очистка окна перед отрисовкой
    draw(window); // Отрисовка графа
    window.display(); // Обновление окна для отображения изменений
}

void Graph::drawPredecessorMatrix(sf::RenderWindow& window) {
    // Отрисовка матрицы предшественников
    for (const auto& row : predecessorMatrixText) {
        for (const auto& text : row) {
            window.draw(text); // Отрисовка каждого текстового элемента матрицы
        }
    }
}

void Graph::drawDistanceMatrix(sf::RenderWindow& window) {
    // Отрисовка матрицы расстояний
    for (const auto& row : distanceMatrixText) {
        for (const auto& text : row) {
            window.draw(text); // Отрисовка каждого текстового элемента матрицы
        }
    }
}

void Graph::updateDistanceMatrixText(const std::vector<std::vector<float>>& matrix) {
    // Очищаем предыдущие данные текстов матрицы расстояний
    distanceMatrixText.clear();
    // Изменяем размер вектора для хранения текстов матрицы согласно размеру входной матрицы
    distanceMatrixText.resize(matrix.size());

    // Проходим по всем элементам входной матрицы
    for (size_t i = 0; i < matrix.size(); ++i) {
        distanceMatrixText[i].resize(matrix[i].size()); // Изменяем размер для текущей строки

        for (size_t j = 0; j < matrix[i].size(); ++j) {
            // Преобразуем значение в строку, заменяя бесконечность на "INF"
            std::string valueStr = (matrix[i][j] == std::numeric_limits<float>::infinity()) ? "INF" : std::to_string(static_cast<int>(matrix[i][j]));

            // Установка шрифта для текстового элемента
            distanceMatrixText[i][j].setFont(font);
            // Установка текста для текстового элемента
            distanceMatrixText[i][j].setString(valueStr);
            // Установка размера текста
            distanceMatrixText[i][j].setCharacterSize(20);
            // Установка цвета текста
            distanceMatrixText[i][j].setFillColor(sf::Color::Black);
            // Установка позиции текста на экране, учитывая индексы i и j
            distanceMatrixText[i][j].setPosition(1000.0f + j * 50.0f, 600.0f + i * 30.0f);
        }
    }
}

void Graph::updatePredecessorMatrixText(const std::vector<std::vector<int>>& matrix) {
    // Очищаем предыдущие данные текстов матрицы предшественников
    predecessorMatrixText.clear();
    // Изменяем размер вектора для хранения текстов матрицы согласно размеру входной матрицы
    predecessorMatrixText.resize(matrix.size());

    // Проходим по всем элементам входной матрицы
    for (size_t i = 0; i < matrix.size(); ++i) {
        predecessorMatrixText[i].resize(matrix[i].size()); // Изменяем размер для текущей строки

        for (size_t j = 0; j < matrix[i].size(); ++j) {
            // Преобразуем значение в строку, заменяя -1 на "-"
            std::string valueStr = (matrix[i][j] == -1) ? "-" : std::to_string(matrix[i][j]);
            // Установка шрифта для текстового элемента
            predecessorMatrixText[i][j].setFont(font);
            // Установка текста для текстового элемента
            predecessorMatrixText[i][j].setString(valueStr);
            // Установка размера текста
            predecessorMatrixText[i][j].setCharacterSize(20);
            // Установка цвета текста
            predecessorMatrixText[i][j].setFillColor(sf::Color::Blue);
            // Установка позиции текста на экране, учитывая индексы i и j
            predecessorMatrixText[i][j].setPosition(1300.0f + j * 50.0f, 600.0f + i * 30.0f);
        }
    }
}
void Graph::toggleMatrixEditing() {
    // Переключаем режим редактирования матрицы
    matrixEditingMode = !matrixEditingMode; // Меняем состояние режима редактирования
    if (matrixEditingMode) {
        updateAdjacencyMatrixText(); // Обновляем текст матрицы смежности при включении режима редактирования
    }
}

void Graph::syncMatrixToEdges() {
    // Очищаем текущий список рёбер
    edges.clear();

    // Проходим по всем элементам матрицы смежности
    for (size_t i = 0; i < adjacencyMatrix.size(); ++i) {
        for (size_t j = 0; j < adjacencyMatrix[i].size(); ++j) {
            // Пропускаем диагональные элементы (i == j)
            if (i == j) continue;

            // Добавляем рёбра в обе стороны для ненаправленных графов
            if (adjacencyMatrix[i][j] != INF && adjacencyMatrix[j][i] != INF) {
                addEdge(i, j, adjacencyMatrix[i][j], 3); // Добавляем двунаправленное ребро
                adjacencyMatrix[j][i] = INF; // Устанавливаем значение в INF, чтобы избежать дубликатов
            }
            // Добавляем однонаправленное ребро, если оно существует
            else if (adjacencyMatrix[i][j] != INF) {
                addEdge(i, j, adjacencyMatrix[i][j], 1); // Добавляем однонаправленное ребро
            }
        }
    }
}
// Выбор ячейки матрицы
void Graph::selectMatrixCell(int x, int y) {
    // Проверяем, что координаты (x, y) находятся в пределах размерности матрицы
    if (x >= 0 && y >= 0 &&
        x < adjacencyMatrix.size() && // Проверяем, что x не выходит за пределы
        y < adjacencyMatrix.size())    // Проверяем, что y не выходит за пределы
    {
        // Если координаты корректны, сохраняем их как выбранные
        selectedMatrixCellX = x; // Сохраняем выбранный индекс по оси X
        selectedMatrixCellY = y; // Сохраняем выбранный индекс по оси Y
        matrixCellInput.clear();  // Очищаем ввод для матричной ячейки
    }
    else {
        // Если координаты некорректны, сбрасываем выбор
        selectedMatrixCellX = -1; // Устанавливаем значение -1 для индекса X
        selectedMatrixCellY = -1; // Устанавливаем значение -1 для индекса Y
    }
}
// Обработка ввода для ячейки
void Graph::handleMatrixInput(sf::Event& event) {
    // Таймер для задержки ввода
    static sf::Clock inputTimer;
    const sf::Time inputCooldown = sf::milliseconds(100); // Устанавливаем задержку в 100 мс

    // Если не в режиме редактирования матрицы, выходим из функции
    if (!matrixEditingMode) return;

    // Проверяем, что выбрана ячейка матрицы
    if (selectedMatrixCellX == -1 || selectedMatrixCellY == -1) return;

    // Обрабатываем событие ввода текста
    if (event.type == sf::Event::TextEntered) {
        // Игнорируем быстрые повторные нажатия
        if (inputTimer.getElapsedTime() < inputCooldown) return;

        // Обработка нажатия клавиши Backspace
        if (event.text.unicode == '\b') {
            // Если есть введённый текст, удаляем последний символ
            if (!matrixCellInput.empty()) {
                matrixCellInput.pop_back(); // Удаляем последний символ
                updateAdjacencyMatrixText(); // Обновляем отображение матрицы
                inputTimer.restart(); // Сбрасываем таймер
            }
            return;
        }

        // Обработка нажатия клавиши Enter
        if (event.text.unicode == '\r') {
            try {
                // Преобразуем введённое значение в число или используем INF
                float value = matrixCellInput.empty() ? INF
                    : (matrixCellInput == "INF" ? INF
                        : std::stof(matrixCellInput)); // Преобразование строки в число

                // Проверяем, что индексы находятся в пределах матрицы
                if (selectedMatrixCellX < adjacencyMatrix.size() &&
                    selectedMatrixCellY < adjacencyMatrix[selectedMatrixCellX].size())
                {
                    // Обновляем значение в матрице смежности
                    adjacencyMatrix[selectedMatrixCellX][selectedMatrixCellY] = value;
                    syncMatrixToEdges(); // Синхронизируем рёбра с матрицей
                }
            }
            catch (...) {
                std::cerr << "Invalid input! Keeping old value.\n"; // Обработка ошибок ввода
            }
            matrixCellInput.clear(); // Очищаем ввод
            updateAdjacencyMatrixText(); // Обновляем отображение матрицы
            inputTimer.restart(); // Сбрасываем таймер
            return;
        }

        // Обработка обычных символов
        if (matrixCellInput.length() < 5) { // Ограничение на длину ввода
            char c = static_cast<char>(event.text.unicode); // Получаем символ из события
            // Проверяем, является ли символ допустимым
            bool isValidChar = isdigit(c) || c == '.' ||
                (c == '-' && matrixCellInput.empty()) || // Разрешаем '-' только в начале
                (c == 'I' && matrixCellInput == "I") || // Проверка на ввод "INF"
                (c == 'N' && matrixCellInput == "IN") ||
                (c == 'F' && matrixCellInput == "INF");

            // Если символ допустимый, добавляем его в ввод
            if (isValidChar) {
                matrixCellInput += c; // Добавляем символ к строке ввода
                updateAdjacencyMatrixText(); // Обновляем отображение матрицы
                inputTimer.restart(); // Сбрасываем таймер
            }
        }
    }
}
// Обновление текста матрицы

void Graph::drawAdjacencyMatrixEditor(sf::RenderWindow& window) const {
    // Проверяем, включен ли режим редактирования матрицы и есть ли текст для отображения
    if (!matrixEditingMode || adjacencyMatrixText.empty()) return;

    // Определяем начальные координаты для фона редактора
    const float startX = 960; // Начальная позиция по оси X
    const float startY = 100;  // Начальная позиция по оси Y
    const int cols = adjacencyMatrix[0].size(); // Количество столбцов в матрице
    const int rows = adjacencyMatrix.size();     // Количество строк в матрице

    // Создаем фон для редактора
    sf::RectangleShape background(sf::Vector2f(cols * 60 + 20, rows * 30 + 20));
    background.setFillColor(sf::Color(200, 200, 200, 220)); // Полупрозрачный цвет фона
    background.setPosition(startX - 10, startY - 10); // Устанавливаем позицию с отступом
    window.draw(background); // Отрисовываем фон на окне

    // Если выбрана ячейка матрицы, создаем выделение для неё
    if (selectedMatrixCellX != -1 && selectedMatrixCellY != -1) {
        sf::RectangleShape highlight(sf::Vector2f(60, 30)); // Создаем прямоугольник для выделения
        highlight.setFillColor(sf::Color(255, 255, 255, 100)); // Полупрозрачный белый цвет
        highlight.setPosition(
            960 + selectedMatrixCellY * 60, // Устанавливаем позицию выделения по оси X
            100 + selectedMatrixCellX * 30   // Устанавливаем позицию выделения по оси Y
        );
        window.draw(highlight); // Отрисовываем выделение на окне
    }

    // Отрисовка текста для каждой ячейки матрицы
    for (const auto& row : adjacencyMatrixText) {
        for (const auto& text : row) {
            window.draw(text); // Отрисовываем текст на окне
        }
    }
}
void Graph::updateAdjacencyMatrixText() {
    // Очищаем вектор текста, чтобы подготовить его для обновления
    adjacencyMatrixText.clear();
    // Проходим по всем строкам матрицы смежности
    for (size_t i = 0; i < adjacencyMatrix.size(); ++i) {
        std::vector<sf::Text> row; // Вектор для хранения текста текущей строки
        // Проходим по всем столбцам текущей строки
        for (size_t j = 0; j < adjacencyMatrix[i].size(); ++j) {
            sf::Text text; // Создаем объект текста
            text.setFont(font); // Устанавливаем шрифт для текста
            // Если ячейка выбрана и есть ввод, показываем введенное значение
            if (i == selectedMatrixCellX && j == selectedMatrixCellY && !matrixCellInput.empty()) {
                text.setString(matrixCellInput); // Устанавливаем строку текста как введенное значение
            }
            else {
                // Устанавливаем строку текста как значение из матрицы
                // Если значение равно INF, отображаем "INF", иначе конвертируем число в строку
                text.setString(adjacencyMatrix[i][j] == INF ? "INF" :
                    std::to_string(static_cast<int>(adjacencyMatrix[i][j])));
            }
            // Устанавливаем размер шрифта и цвет текста
            text.setCharacterSize(18); // Размер шрифта
            text.setFillColor(sf::Color::Black); // Цвет текста
            // Устанавливаем позицию текста в зависимости от индексов ячейки
            text.setPosition(960 + j * 60, 100 + i * 30);
            row.push_back(text); // Добавляем текст в текущую строку
        }
        adjacencyMatrixText.push_back(row); // Добавляем строку текста в общий вектор
    }
}