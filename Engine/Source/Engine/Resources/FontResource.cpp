#include <Engine/Resources/FontResource.hpp>
#include <SFML/Graphics.hpp>
#include <iostream>
#include <Engine/System/Logger.hpp>


bool FontResource::Load(const std::filesystem::path& path) {
    if (!font.loadFromFile(path.string())) {
        Logger::LogErrF("Failed to load font from: {}", path.string());
        return false;
    }
    return true;
}

bool FontResource::Save(const std::filesystem::path& path)
{
    return false;
}

void FontResource::Release() {
    font = sf::Font();
}

//int main() {
//    // Создание окна
//    sf::RenderWindow window(sf::VideoMode(800, 600), "Font Resource Test");
//
//    // Создание ресурса шрифта
//    FontResource fontResource;
//
//    // Путь к шрифту (замените на актуальный путь к вашему шрифту)
//    std::filesystem::path fontPath = "path/to/font.ttf";
//
//    // Попытка загрузить шрифт
//    try {
//        fontResource.Load(fontPath);
//    }
//    catch (const std::exception& e) {
//        std::cerr << "Ошибка загрузки шрифта: " << e.what() << std::endl;
//        return 1; // Завершение программы при ошибке загрузки
//    }
//
//    // Создание текстового объекта с загруженным шрифтом
//    sf::Text text;
//    text.setFont(fontResource.font); // Установка загруженного шрифта
//    text.setString("Hello, SFML!");  // Установка текста
//    text.setCharacterSize(30);        // Установка размера текста
//    text.setFillColor(sf::Color::White); // Установка цвета текста
//    text.setPosition(100, 100);       // Установка позиции текста
//
//    // Основной игровой цикл
//    while (window.isOpen()) {
//        sf::Event event;
//        while (window.pollEvent(event)) {
//            if (event.type == sf::Event::Closed)
//                window.close(); // Закрытие окна
//        }
//
//        // Очистка окна
//        window.clear(sf::Color::Black);
//        // Отрисовка текста
//        window.draw(text);
//        // Отображение содержимого окна
//        window.display();
//    }
//
//    // Освобождение ресурсов
//    fontResource.Release(); // Освобождение ресурса шрифта
//
//    return 0; // Завершение программы
//}