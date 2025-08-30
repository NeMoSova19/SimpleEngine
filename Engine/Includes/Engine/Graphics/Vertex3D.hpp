#pragma once
#include <Engine/Graphics/PrimitiveType.hpp>
#include <Engine/Core/Vector2.hpp>
#include <Engine/Core/Vector3.hpp>
#include <Engine/Core/Color.hpp>
#include <GL/glew.h>
#include <vector>

struct Vertex3D {
    Vertex3D() = default;
    Vertex3D(Vector3 pos);
    Vertex3D(Vector3 pos, Vector2 uv);
    Vertex3D(Vector3 pos, Vector2 uv, RGBA col);

    Vector3 position;
    Vector2 uv;
    float r{ 1.f }, g{ 1.f }, b{ 1.f }, a{ 1.f };
};

struct Vertex3DArray {
    enum class Usage : GLenum
    {
        Stream = GL_STREAM_DRAW,  //!< Constantly changing data
        Dynamic = GL_DYNAMIC_DRAW, //!< Occasionally changing data
        Static = GL_STATIC_DRAW   //!< Rarely changing data
    };

    Vertex3DArray(Vertex3DArray const& copy) = delete;
    Vertex3DArray();
    Vertex3DArray(size_t s);
    Vertex3DArray(PrimitiveType t);
    Vertex3DArray(size_t s, PrimitiveType t);
    ~Vertex3DArray();

    void SetUsage(Usage use);

    Usage GetUsage() const;

    void Resize(size_t ns);

    void Clear();

    void Append(const Vertex3D& vertex);
    void Append(Vertex3D&& vertex);
    void SetVertexes(std::vector<Vertex3D>& idx);

    // Обновляет VBO и привязанные атрибуты
    void Update();

    // Устанавливает индексы для EBO и обновляет его данные
    void SetIndices(const std::vector<GLuint>& idx);
    void SetIndices(std::vector<GLuint>&& idx);

    // Обновляет данные индексов (EBO)
    void UpdateIndices();

    Vertex3D& operator[](size_t i);

    size_t Size() const;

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
    std::vector<Vertex3D> arr;
    std::vector<GLuint> indices;
};