#include <Engine/Graphics/Vertex3D.hpp>

Vertex3DArray::Vertex3DArray() {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
}
Vertex3DArray::Vertex3DArray(size_t s) {
    arr.resize(s);
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
}
Vertex3DArray::Vertex3DArray(PrimitiveType t) : type(t) {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
}
Vertex3DArray::Vertex3DArray(size_t s, PrimitiveType t) : type(t) {
    arr.resize(s);
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
}
Vertex3DArray::~Vertex3DArray()
{
    glDeleteBuffers(1, &EBO);
    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);
}

void Vertex3DArray::SetUsage(Usage use) {
    usage = use;
}

Vertex3DArray::Usage Vertex3DArray::GetUsage() const {
    return usage;
}

void Vertex3DArray::Resize(size_t ns) {
    arr.resize(ns);
}

void Vertex3DArray::Clear() {
    arr.resize(0);
    indices.resize(0);
}

void Vertex3DArray::Append(const Vertex3D& vertex) {
    arr.emplace_back(vertex);
}

void Vertex3DArray::Append(Vertex3D&& vertex) {
    arr.emplace_back(std::move(vertex));
}

void Vertex3DArray::SetVertexes(std::vector<Vertex3D>& idx)
{
    arr.swap(idx);
}

// Обновляет VBO и привязанные атрибуты
void Vertex3DArray::Update() {
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, arr.size() * sizeof(Vertex3D), arr.data(), (GLenum)usage);

    // Позиция (3 компоненты)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex3D), (GLvoid*)(0 * sizeof(float)));
    glEnableVertexAttribArray(0);
    // UV (2 компоненты)
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex3D), (GLvoid*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    // Цвет (4 компоненты)
    glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex3D), (GLvoid*)(5 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

// Устанавливает индексы для EBO и обновляет его данные
void Vertex3DArray::SetIndices(const std::vector<GLuint>& idx) {
    indices = idx;
    //UpdateIndices();
}

void Vertex3DArray::SetIndices(std::vector<GLuint>&& idx) {
    indices = std::move(idx);
    //UpdateIndices();
}

// Обновляет данные индексов (EBO)
void Vertex3DArray::UpdateIndices() {
    glBindVertexArray(VAO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint), indices.data(), (GLenum)usage);
    // Не размыкать GL_ELEMENT_ARRAY_BUFFER, он остается связанным с VAO
    glBindVertexArray(0);
}

Vertex3D& Vertex3DArray::operator [] (size_t i) {
    return arr[i];
}

size_t Vertex3DArray::Size() const {
    return arr.size();
}

bool Vertex3DArray::Empty() const noexcept
{
    return arr.empty();
}

void Vertex3DArray::SetPrimitiveType(PrimitiveType t) {
    type = t;
}

PrimitiveType Vertex3DArray::GetPrimitiveType() const {
    return type;
}

void Vertex3DArray::Draw() const {
    if (arr.empty()) return;
    glBindVertexArray(VAO);
    if (!indices.empty()) {
        glDrawElements((GLenum)type, (GLsizei)indices.size(), GL_UNSIGNED_INT, 0);
    }
    else {
        glDrawArrays((GLenum)type, 0, (GLsizei)arr.size());
    }
    glBindVertexArray(0);
}

Vertex3D::Vertex3D(Vector3 pos)
{
    position = pos;
}

Vertex3D::Vertex3D(Vector3 pos, Vector2 _uv)
{
    position = pos;
    uv = _uv;
}

Vertex3D::Vertex3D(Vector3 pos, Vector2 _uv, RGBA col)
{
    position = pos;
    uv = _uv;
    r = col.r;
    g = col.g;
    b = col.b;
    a = col.a;
}
