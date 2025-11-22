#pragma once
#include <Engine/Graphics/PrimitiveType.hpp>
#include <Engine/Core/Vector2.hpp>
#include <Engine/Core/Vector3.hpp>
#include <Engine/Core/Color.hpp>
#include <GL/glew.h>
#include <vector>
#include <memory>

enum class VertexFormat : GLuint {
    Position    = 0,
    UV          = 1,
    Color       = 2,
    Normal      = 3,
    Position2D  = 4,
    // ...
};


struct ENGINE_API IVertexBuffer {
    IVertexBuffer(VertexFormat vf) 
        :vf(vf) 
    {
        glCreateBuffers(1, &VBO); 
    };
    virtual ~IVertexBuffer() { glDeleteBuffers(1, &VBO); }

    virtual void Resize(size_t size) = 0;

    virtual void Reserve(size_t size) = 0;

    virtual size_t Size() const = 0;

    GLuint GetVBO() const {
        return VBO;
    }

    virtual bool Empty() const = 0;

    virtual const void* Data() const = 0;

    VertexFormat GetVertexFormat() const {
        return vf;
    }

    bool GetNeedNormalize() const {
        return needNormalize;
    }

    void SetNeedNormalize(bool val) {
        wasChanged |= needNormalize ^ val;
        needNormalize = val;
    }

    bool GetChangedState() const {
        return wasChanged;
    }

    void ResetChangedState() {
        wasChanged = false;
    }

    virtual size_t GetValueSizeof() const = 0;

protected:
    GLuint VBO{ 0 };
    VertexFormat vf;
    bool wasChanged{ false };
    bool needNormalize{ false };
};

template<typename T>
struct ENGINE_API VertexBuffer : IVertexBuffer
{
    VertexBuffer(VertexFormat vf, size_t size = 0) :IVertexBuffer(vf) { data.resize(size); };
    VertexBuffer(VertexFormat vf, std::vector<T> const& data_) :IVertexBuffer(vf) { Copy(data_); };
    virtual ~VertexBuffer() { }

    static std::shared_ptr<VertexBuffer<T>> Create(VertexFormat vf, size_t size = 0)
    {
        return std::make_shared<VertexBuffer<T>>(vf, size);
    }
    static std::shared_ptr<VertexBuffer<T>> Create(VertexFormat vf, std::vector<T> const& data_)
    {
        return std::make_shared<VertexBuffer<T>>(vf, data_);
    }

    size_t GetValueSizeof() const override {
        return sizeof(T);
    }

    void Resize(size_t size) override {
        data.resize(size);
        wasChanged = true;
    }
    
    void Resize(size_t size, T const& val) {
        data.resize(size, val);
        wasChanged = true;
    }

    void Reserve(size_t size) override {
        data.reserve(size);
    }

    size_t Size() const override {
        return data.size();
    }

    bool Empty() const override {
        return data.empty();
    }

    const void* Data() const override {
        return data.data();
    }

    void Set(size_t ind, T const& val) {
        if (ind > data.size()) return;
        data[ind] = val;
        wasChanged = true;
    }

    void Set(size_t ind, T && val) {
        if (ind > data.size()) return;
        data[ind] = val;
        wasChanged = true;
    }

    T const& At(size_t ind) {
        return data.at(ind);
    }

    void Append(T const& val) {
        data.emplace_back(val);
        wasChanged = true;
    }

    void Append(T && val) {
        data.emplace_back(val);
        wasChanged = true;
    }

    void Swap(std::vector<T>& val) {
        data.swap(val);
        wasChanged = true;
    }

    void Copy(std::vector<T> const& val) {
        data = val;
        wasChanged = true;
    }

    void Copy(std::vector<T> && val) {
        data = val;
        wasChanged = true;
    }

private:
    std::vector<T> data;
};


struct ENGINE_API VertexAdvanced {
    //VertexBuffer<Vector3> position  { VertexFormat::Position}; // обязательный
    //VertexBuffer<Vector3> normal    { VertexFormat::Normal };  // опц. в будущем будут убраны
    //VertexBuffer<RGBA> color        { VertexFormat::Color};
    //VertexBuffer<Vector2> uv        { VertexFormat::UV };

    enum Usage : GLenum
    {
        Stream = GL_STREAM_DRAW,  //!< Constantly changing data
        Dynamic = GL_DYNAMIC_DRAW, //!< Occasionally changing data
        Static = GL_STATIC_DRAW   //!< Rarely changing data
    };

    VertexAdvanced(VertexAdvanced const& copy) = delete;
    VertexAdvanced();
    VertexAdvanced(PrimitiveType t);
    ~VertexAdvanced();

    static std::shared_ptr<VertexAdvanced> Create(PrimitiveType t = PrimitiveType::Triangles);

    void Clear();

    void SetPrimitiveType(PrimitiveType t);

    bool Empty() const;

    void Draw();

    void Reset();

    bool HasFormat(VertexFormat vf);
    std::shared_ptr<IVertexBuffer> Get(VertexFormat vf);
    void Add(std::shared_ptr<IVertexBuffer> vb);
    template<class T>
    void Add(std::shared_ptr<T> vb) {
        std::shared_ptr<IVertexBuffer> temp = std::dynamic_pointer_cast<IVertexBuffer>(vb);
        if (temp) Add(temp);
    }

    void SetIndices(std::vector<GLuint> inds);
    void AddIndices(std::vector<GLuint> inds);

private:
    GLuint VAO{ 0 };
    GLuint EBO{ 0 };
    bool indicesNeedUpdate{ false };
    std::map<GLuint, std::shared_ptr<IVertexBuffer>> buffers;
    size_t size{ 0 };
    Usage usage{ Usage::Static };
    PrimitiveType type{ PrimitiveType::Triangles };
    std::vector<GLuint> indices;
public:
    void Update();
    void UpdateIndices();
};

//template<typename T>
//inline std::shared_ptr<VertexBuffer<T>> VertexBuffer<T>::Create(VertexFormat vf, size_t size)
//{
//    return std::make_shared<VertexBuffer<T>>(vf, size);
//}
//
//template<typename T>
//inline std::shared_ptr<VertexBuffer<T>> VertexBuffer<T>::Create(VertexFormat vf, std::vector<T> const& data_)
//{
//    
//}