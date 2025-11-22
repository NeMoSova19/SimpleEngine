#pragma once
#include <Engine/Graphics/PrimitiveType.hpp>
#include <Engine/Core/Vector2.hpp>
#include <Engine/Core/Color.hpp>
#include <GL/glew.h>
#include <vector>

//struct [[deprecated]] Vertex2D {
//    Vector2 position;
//    Vector2 uv;
//    RGBA color;
//};
//
//struct [[deprecated]] Vertex2DArray {
//    enum class Usage : GLenum
//    {
//        Stream = GL_STREAM_DRAW,  //!< Constantly changing data
//        Dynamic = GL_DYNAMIC_DRAW, //!< Occasionally changing data
//        Static = GL_STATIC_DRAW   //!< Rarely changing data
//    };
//
//    Vertex2DArray(Vertex2DArray const& copy) = delete;
//    Vertex2DArray();
//    Vertex2DArray(size_t s);
//    Vertex2DArray(PrimitiveType t);
//    Vertex2DArray(size_t s, PrimitiveType t);
//    ~Vertex2DArray();
//
//    void SetUsage(Usage use);
//
//    Usage GetUsage() const;
//
//    void Resize(size_t ns);
//
//    void Clear();
//
//    void Append(const Vertex2D& vertex);
//
//    // Обновляет VBO и привязанные атрибуты
//    void Update();
//
//    // Устанавливает индексы для EBO и обновляет его данные
//    void SetIndices(const std::vector<GLuint>& idx);
//
//    // Обновляет данные индексов (EBO)
//    void UpdateIndices();
//
//    Vertex2D& operator[](size_t i);
//
//    constexpr size_t Size() const;
//
//    bool Empty() const noexcept;
//
//    void SetPrimitiveType(PrimitiveType t);
//
//    PrimitiveType GetPrimitiveType() const;
//
//    void Draw() const;
//
//private:
//    GLuint VAO;
//    GLuint VBO;
//    GLuint EBO;
//
//    Usage usage{ Usage::Static };
//    PrimitiveType type{ PrimitiveType::Triangles };
//    std::vector<Vertex2D> arr;
//    std::vector<GLuint> indices;
//};