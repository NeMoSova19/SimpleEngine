//#include <Engine/Graphics/Vertex2D.hpp>
//
//Vertex2DArray::Vertex2DArray() {
//    glGenVertexArrays(1, &VAO);
//    glGenBuffers(1, &VBO);
//    glGenBuffers(1, &EBO);
//}
//Vertex2DArray::Vertex2DArray(size_t s) {
//    arr.resize(s);
//    glGenVertexArrays(1, &VAO);
//    glGenBuffers(1, &VBO);
//    glGenBuffers(1, &EBO);
//}
//Vertex2DArray::Vertex2DArray(PrimitiveType t) : type(t) {
//    glGenVertexArrays(1, &VAO);
//    glGenBuffers(1, &VBO);
//    glGenBuffers(1, &EBO);
//}
//Vertex2DArray::Vertex2DArray(size_t s, PrimitiveType t) : type(t) {
//    arr.resize(s);
//    glGenVertexArrays(1, &VAO);
//    glGenBuffers(1, &VBO);
//    glGenBuffers(1, &EBO);
//}
//Vertex2DArray::~Vertex2DArray()
//{
//    glDeleteBuffers(1, &EBO);
//    glDeleteBuffers(1, &VBO);
//    glDeleteVertexArrays(1, &VAO);
//}
//
//void Vertex2DArray::SetUsage(Usage use) {
//    usage = use;
//}
//
//Vertex2DArray::Usage Vertex2DArray::GetUsage() const {
//    return usage;
//}
//
//void Vertex2DArray::Resize(size_t ns) {
//    arr.resize(ns);
//}
//
//void Vertex2DArray::Clear() {
//    arr.resize(0);
//    Update();
//}
//
//void Vertex2DArray::Append(const Vertex2D& vertex) {
//    arr.emplace_back(vertex);
//}
//
//// Обновляет VBO и привязанные атрибуты
//void Vertex2DArray::Update() {
//    glBindVertexArray(VAO);
//    glBindBuffer(GL_ARRAY_BUFFER, VBO);
//    glBufferData(GL_ARRAY_BUFFER, arr.size() * sizeof(Vertex2D), arr.data(), (GLenum)usage);
//
//    // Позиция (2 компоненты)
//    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex2D), (GLvoid*)(0 * sizeof(float)));
//    glEnableVertexAttribArray(0);
//    // UV (2 компоненты)
//    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex2D), (GLvoid*)(2 * sizeof(float)));
//    glEnableVertexAttribArray(1);
//    // Цвет (4 компоненты)
//    glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex2D), (GLvoid*)(4 * sizeof(float)));
//    glEnableVertexAttribArray(2);
//
//    glBindVertexArray(0);
//    glBindBuffer(GL_ARRAY_BUFFER, 0);
//}
//
//// Устанавливает индексы для EBO и обновляет его данные
//void Vertex2DArray::SetIndices(const std::vector<GLuint>& idx) {
//    indices = idx;
//    UpdateIndices();
//}
//
//// Обновляет данные индексов (EBO)
//void Vertex2DArray::UpdateIndices() {
//    glBindVertexArray(VAO);
//    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
//    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint), indices.data(), (GLenum)usage);
//    // Не размыкать GL_ELEMENT_ARRAY_BUFFER, он остается связанным с VAO
//    glBindVertexArray(0);
//}
//
//Vertex2D& Vertex2DArray::operator [] (size_t i) {
//    return arr[i];
//}
//
//constexpr size_t Vertex2DArray::Size() const {
//    return arr.size();
//}
//
//bool Vertex2DArray::Empty() const noexcept
//{
//    return arr.empty();
//}
//
//void Vertex2DArray::SetPrimitiveType(PrimitiveType t) {
//    type = t;
//}
//
//PrimitiveType Vertex2DArray::GetPrimitiveType() const {
//    return type;
//}
//
//void Vertex2DArray::Draw() const {
//    if (arr.empty()) return;
//    glBindVertexArray(VAO);
//    if (!indices.empty()) {
//        glDrawElements((GLenum)type, (GLsizei)indices.size(), GL_UNSIGNED_INT, 0);
//    }
//    else {
//        glDrawArrays((GLenum)type, 0, (GLsizei)arr.size());
//    }
//    glBindVertexArray(0);
//}