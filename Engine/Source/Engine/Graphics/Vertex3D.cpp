#include <Engine/Graphics/Vertex3D.hpp>


VertexAdvanced::VertexAdvanced()
{
    glCreateVertexArrays(1, &VAO);  // современный способ вместо glGenVertexArrays
    glCreateBuffers(1, &EBO);       // современный способ вместо glGenBuffers
}

VertexAdvanced::VertexAdvanced(PrimitiveType t) : type(t)
{
    glCreateVertexArrays(1, &VAO);
    glCreateBuffers(1, &EBO);
}

VertexAdvanced::~VertexAdvanced()
{
    if (EBO != 0) glDeleteBuffers(1, &EBO);
    if (VAO != 0) glDeleteVertexArrays(1, &VAO);
}

std::shared_ptr<VertexAdvanced> VertexAdvanced::Create(PrimitiveType t)
{
    return std::make_shared<VertexAdvanced>(t);
}

void VertexAdvanced::Clear()
{
    size = 0;
    for (auto& [k, v] : buffers) {
        v->Resize(0);
    }
    indices.clear();
}

void VertexAdvanced::SetPrimitiveType(PrimitiveType t) 
{
    type = t;
}

bool VertexAdvanced::Empty() const 
{
    return !(buffers.contains((GLuint)VertexFormat::Position) && !buffers.at((GLuint)VertexFormat::Position)->Empty());
    //for (auto& [k, v] : buffers) {
    //    if (!v->Empty()) return false;
    //}
    //return true;
}

void VertexAdvanced::Draw()
{
    Update();
    if (!size) return;

    glBindVertexArray(VAO);
    if (!indices.empty()) {
        if (indicesNeedUpdate) {
            indicesNeedUpdate = false;
            UpdateIndices();
        }
        glDrawElements((GLenum)type, (GLsizei)indices.size(), GL_UNSIGNED_INT, 0);
    }
    else {
        glDrawArrays((GLenum)type, 0, (GLsizei)size);
    }
    glBindVertexArray(0);
}

void VertexAdvanced::Reset()
{
    // Отвязать все буферы от VAO
    for (auto& [i, _] : buffers) {
        glDisableVertexArrayAttrib(VAO, i);
        glVertexArrayVertexBuffer(VAO, i, 0, 0, 0);
        glVertexArrayAttribBinding(VAO, i, 0);
    }

    ////Отвязать индексный буфер (EBO)
    //glVertexArrayElementBuffer(VAO, 0);

    // Очистить данные
    size = 0;
    buffers = {};
    usage = Usage::Static;
    type = PrimitiveType::Triangles;
}

bool VertexAdvanced::HasFormat(VertexFormat vf)
{
    return buffers.contains((GLuint)vf);
}

std::shared_ptr<IVertexBuffer> VertexAdvanced::Get(VertexFormat vf)
{
    return buffers[(GLuint)vf];
}

void VertexAdvanced::Add(std::shared_ptr<IVertexBuffer> vb)
{
    buffers[(GLuint)vb->GetVertexFormat()] = vb;
}

void VertexAdvanced::SetIndices(std::vector<GLuint> inds)
{
    indices.swap(inds);
    indicesNeedUpdate = true;
}

void VertexAdvanced::AddIndices(std::vector<GLuint> inds)
{
    indices.insert(indices.end(), inds.begin(), inds.end());
    indicesNeedUpdate = true;
}

void VertexAdvanced::UpdateIndices()
{
    if (!indices.empty())
    {
        glNamedBufferData(EBO, indices.size() * sizeof(GLuint), indices.data(), (GLenum)usage);
        glVertexArrayElementBuffer(VAO, EBO);
    }
}

void VertexAdvanced::Update()
{
    if (buffers.empty()) return;

    bool needUpdateAll{ false };
    bool needUpdate{ false };
    size_t cur_size = (size_t)-1;

    for (auto& [k, v] : buffers) {
        needUpdate |= v->GetChangedState();
        cur_size = v->Empty() ? cur_size : std::min(cur_size, v->Size());
    }

    if (!needUpdate) return;

    needUpdateAll = cur_size != size;
    size = cur_size;

    // --- Helper lambda для загрузки любого VertexBuffer ---
    auto uploadBuffer = [&](std::shared_ptr<IVertexBuffer>& vb, GLenum type)
        {
            const GLuint attribIndex = static_cast<GLuint>(vb->GetVertexFormat());
            const size_t valueSizeof = vb->GetValueSizeof();
            const GLuint components = valueSizeof / sizeof(float);

            if (!vb->Empty())
            {
                // Обновляем данные на GPU, если изменились
                if (vb->GetChangedState() || needUpdateAll)
                {
                    glNamedBufferData(vb->GetVBO(),
                        size * valueSizeof,
                        vb->Data(),
                        static_cast<GLenum>(usage));
                    vb->ResetChangedState();

                    // Настраиваем связь буфера с VAO
                    glVertexArrayVertexBuffer(VAO, attribIndex, vb->GetVBO(), 0, valueSizeof);
                    glEnableVertexArrayAttrib(VAO, attribIndex);
                    glVertexArrayAttribFormat(VAO, attribIndex, components, type, vb->GetNeedNormalize(), 0);
                    glVertexArrayAttribBinding(VAO, attribIndex, attribIndex);
                }
            }
            else // Буфер пустой: отключаем массив и задаём дефолтное значение
            {
                glDisableVertexArrayAttrib(VAO, attribIndex);
                switch (components)
                {
                case 1:
                    glVertexAttrib1f(attribIndex, 0.0f);
                    break;

                case 2:
                    glVertexAttrib2f(attribIndex, 0.0f, 0.0f);
                    break;

                case 3:
                    glVertexAttrib3f(attribIndex, 0.0f, 0.0f, 0.0f);
                    break;

                case 4:
                    glVertexAttrib4f(attribIndex, 0.0f, 0.0f, 0.0f, 1.0f);
                    break;

                default:
                    glVertexAttrib4f(attribIndex, 0.0f, 0.0f, 0.0f, 1.0f);
                    break;
                }
            }
        };
    
    // --- Загрузка активных буферов ---
    for (auto& [k, v] : buffers) {
        uploadBuffer(v, GL_FLOAT);
    }
}


//////////////////////////////////////////////////////////////////////////////////////////////////////

//Vertex3DArray::Vertex3DArray() {
//    glGenVertexArrays(1, &VAO);
//    glGenBuffers(1, &VBO);
//    glGenBuffers(1, &EBO);
//}
//Vertex3DArray::Vertex3DArray(size_t s) {
//    arr.resize(s);
//    glGenVertexArrays(1, &VAO);
//    glGenBuffers(1, &VBO);
//    glGenBuffers(1, &EBO);
//}
//Vertex3DArray::Vertex3DArray(PrimitiveType t) : type(t) {
//    glGenVertexArrays(1, &VAO);
//    glGenBuffers(1, &VBO);
//    glGenBuffers(1, &EBO);
//}
//Vertex3DArray::Vertex3DArray(size_t s, PrimitiveType t) : type(t) {
//    arr.resize(s);
//    glGenVertexArrays(1, &VAO);
//    glGenBuffers(1, &VBO);
//    glGenBuffers(1, &EBO);
//}
//Vertex3DArray::~Vertex3DArray()
//{
//    glDeleteBuffers(1, &EBO);
//    glDeleteBuffers(1, &VBO);
//    glDeleteVertexArrays(1, &VAO);
//}
//
//void Vertex3DArray::SetUsage(Usage use) {
//    usage = use;
//}
//
//Vertex3DArray::Usage Vertex3DArray::GetUsage() const {
//    return usage;
//}
//
//void Vertex3DArray::Resize(size_t ns) {
//    arr.resize(ns);
//}
//
//void Vertex3DArray::Clear() {
//    arr.resize(0);
//    indices.resize(0);
//}
//
//void Vertex3DArray::Append(const Vertex3D& vertex) {
//    arr.emplace_back(vertex);
//}
//
//void Vertex3DArray::Append(Vertex3D&& vertex) {
//    arr.emplace_back(std::move(vertex));
//}
//
//void Vertex3DArray::SetVertexes(std::vector<Vertex3D>& idx)
//{
//    arr.swap(idx);
//}
//
//// Обновляет VBO и привязанные атрибуты
//void Vertex3DArray::Update() {
//    glBindVertexArray(VAO);
//    glBindBuffer(GL_ARRAY_BUFFER, VBO);
//    glBufferData(GL_ARRAY_BUFFER, arr.size() * sizeof(Vertex3D), arr.data(), (GLenum)usage);
//
//    // Позиция (3 компоненты)
//    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex3D), (GLvoid*)(0 * sizeof(float)));
//    glEnableVertexAttribArray(0);
//    // UV (2 компоненты)
//    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex3D), (GLvoid*)(3 * sizeof(float)));
//    glEnableVertexAttribArray(1);
//    // Цвет (4 компоненты)
//    glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex3D), (GLvoid*)(5 * sizeof(float)));
//    glEnableVertexAttribArray(2);
//
//    glBindVertexArray(0);
//    glBindBuffer(GL_ARRAY_BUFFER, 0);
//}
//
//// Устанавливает индексы для EBO и обновляет его данные
//void Vertex3DArray::SetIndices(const std::vector<GLuint>& idx) {
//    indices = idx;
//    //UpdateIndices();
//}
//
//void Vertex3DArray::SetIndices(std::vector<GLuint>&& idx) {
//    indices = std::move(idx);
//    //UpdateIndices();
//}
//
//// Обновляет данные индексов (EBO)
//void Vertex3DArray::UpdateIndices() {
//    glBindVertexArray(VAO);
//    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
//    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint), indices.data(), (GLenum)usage);
//    // Не размыкать GL_ELEMENT_ARRAY_BUFFER, он остается связанным с VAO
//    glBindVertexArray(0);
//}
//
//Vertex3D& Vertex3DArray::operator [] (size_t i) {
//    return arr[i];
//}
//
//size_t Vertex3DArray::Size() const {
//    return arr.size();
//}
//
//bool Vertex3DArray::Empty() const noexcept
//{
//    return arr.empty();
//}
//
//void Vertex3DArray::SetPrimitiveType(PrimitiveType t) {
//    type = t;
//}
//
//PrimitiveType Vertex3DArray::GetPrimitiveType() const {
//    return type;
//}
//
//void Vertex3DArray::Draw() const {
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
//
//Vertex3D::Vertex3D(Vector3 pos)
//{
//    position = pos;
//}
//
//Vertex3D::Vertex3D(Vector3 pos, Vector2 _uv)
//{
//    position = pos;
//    uv = _uv;
//}
//
//Vertex3D::Vertex3D(Vector3 pos, Vector2 _uv, RGBA col)
//{
//    position = pos;
//    uv = _uv;
//    color = col;
//}
