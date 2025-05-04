#pragma once
#include <Engine/Core/Vector2.hpp>
#include <Engine/Core/Color.hpp>
#include <GL/glew.h>
#include <vector>


struct Vertex2D {
    Vector2T<float> position;
    Vector2T<float> uv;
    RGBA_ color;
};

//struct Vertex3D {
//    Vector3 position;
//    Vector2 uv;
//    float r{ 1.f }, g{ 1.f }, b{ 1.f }, a{ 1.f };
//};

enum class PrimitiveType : GLenum {
    Points = GL_POINTS,                   // –исует отдельные точки
    Lines = GL_LINES,                    // –исует отдельные отрезки (кажда€ пара вершин формирует линию)
    LineStrip = GL_LINE_STRIP,               // –исует непрерывную ломаную линию, соедин€€ вершины последовательно
    LineLoop = GL_LINE_LOOP,                // –исует замкнутую ломаную линию, соедин€€ последнюю вершину с первой
    Triangles = GL_TRIANGLES,                // –исует треугольники (кажда€ группа из 3 вершин формирует треугольник)
    TriangleStrip = GL_TRIANGLE_STRIP,           // –исует ленту треугольников, где кажда€ нова€ вершина образует треугольник с предыдущими двум€
    TriangleFan = GL_TRIANGLE_FAN,             // –исует веер треугольников, где перва€ вершина фиксирована, а кажда€ пара следующих образует треугольник

    // јдъ€зентные примитивы (используютс€ дл€ геометрических шейдеров, чтобы предоставить информацию о соседних вершинах)
    LinesAdjacency = GL_LINES_ADJACENCY,          // –исует линии с дополнительной информацией о соседних вершинах
    LineStripAdjacency = GL_LINE_STRIP_ADJACENCY,     // –исует ломаную линию с информацией о соседних вершинах
    TrianglesAdjacency = GL_TRIANGLES_ADJACENCY,      // –исует треугольники с информацией о соседних вершинах
    TriangleStripAdjacency = GL_TRIANGLE_STRIP_ADJACENCY, // –исует ленту треугольников с информацией о соседних вершинах

    // ѕримитив дл€ тессел€ции
    Patches = GL_PATCHES                   // –исует патчи, которые могут быть дополнительно обработаны тессел€ционным шейдером
};

struct Vertex2DArray {
    enum class Usage : GLenum
    {
        Stream = GL_STREAM_DRAW,  //!< Constantly changing data
        Dynamic = GL_DYNAMIC_DRAW, //!< Occasionally changing data
        Static = GL_STATIC_DRAW   //!< Rarely changing data
    };

    Vertex2DArray(Vertex2DArray const& copy) = delete;
    Vertex2DArray();
    Vertex2DArray(size_t s);
    Vertex2DArray(PrimitiveType t);
    Vertex2DArray(size_t s, PrimitiveType t);
    ~Vertex2DArray();

    void SetUsage(Usage use);

    Usage GetUsage() const;

    void Resize(size_t ns);

    void Clear();

    void Append(const Vertex2D& vertex);

    // ќбновл€ет VBO и прив€занные атрибуты
    void Update();

    // ”станавливает индексы дл€ EBO и обновл€ет его данные
    void SetIndices(const std::vector<GLuint>& idx);

    // ќбновл€ет данные индексов (EBO)
    void UpdateIndices();

    Vertex2D& operator[](size_t i);

    constexpr size_t Size() const;

    bool Empty() const noexcept;

    void SetPrimitiveType(PrimitiveType t);

    PrimitiveType GetPrimitiveType() const;

    void Draw() const;

private:
    GLuint VAO;
    GLuint VBO;
    GLuint EBO;

    Usage usage{ Usage::Static };
    PrimitiveType type{ PrimitiveType::Triangles };
    std::vector<Vertex2D> arr;
    std::vector<GLuint> indices;
};