#include <Engine/Resources/ImageResource.hpp>
#include <SFML/Graphics.hpp>
#include <iostream>

void ImageResource::Load(const std::filesystem::path& path) {
    if (!texture.loadFromFile(path.string())) {
        throw std::runtime_error("Failed to load image from " + path.string());
    }

    image = texture.copyToImage();

    std::cout << "Image loaded successfully from " << path << "\n";
}

void ImageResource::Save(const std::filesystem::path& path) {
    if (!image.saveToFile(path.string())) {
        throw std::runtime_error("Failed to save image to " + path.string());
    }
    std::cout << "Image saved successfully to " << path << "\n";
}

void ImageResource::Release() {
    texture = sf::Texture(); 
    image = sf::Image();
}

//int main() {
//    std::filesystem::path loadPath = "external\\local-path";
//    std::filesystem::path savePath = "external\\local-path\\test1.png";
//    
//    try {
//        ImageResource image;
//        image.Load(loadPath);             
//        image.Save(savePath);             
//        image.Release();                  
//    }
//    catch (const std::runtime_error& e) {
//        std::cerr << "Error: " << e.what() << "\n";
//    }
//
//    return 0;
//}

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

