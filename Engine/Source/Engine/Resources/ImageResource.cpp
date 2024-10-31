#include <Engine/Resources/ImageResource.hpp>
#include <SFML/Graphics.hpp>
#include <iostream>

void ImageResource::Load(const std::filesystem::path& path) {
    if (!texture.loadFromFile(path.string())) {
        throw std::runtime_error("Failed to load image from " + path.string());
    }
}

void ImageResource::Save(const std::filesystem::path& path) {
}

void ImageResource::Release() {
    texture = sf::Texture(); 
}

//int main() {
//    // Создание окна
//    sf::RenderWindow window(sf::VideoMode(800, 600), "Image Resource Test");
//
//    // Создание ресурса изображения
//    ImageResource imageResource;
//
//    // Путь к изображению (замените на актуальный путь к вашему изображению)
//    std::filesystem::path imagePath = "path/to/image.png";
//
//    // Попытка загрузить изображение
//    try {
//        imageResource.Load(imagePath);
//    }
//    catch (const std::exception& e) {
//        std::cerr << "Ошибка загрузки изображения: " << e.what() << std::endl;
//        return 1; // Завершение программы при ошибке загрузки
//    }
//
//    // Создание спрайта с загруженным изображением
//    sf::Sprite sprite;
//    sprite.setTexture(imageResource.texture); // Установка текстуры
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
//        // Отрисовка спрайта
//        window.draw(sprite);
//        // Отображение содержимого окна
//        window.display();
//    }
//
//    // Освобождение ресурсов
//    imageResource.Release(); // Освобождение ресурса изображения
//
//    return 0; // Завершение программы
//}