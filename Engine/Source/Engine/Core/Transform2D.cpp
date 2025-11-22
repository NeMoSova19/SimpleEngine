#include <Engine/Core/GameObject.hpp>
#include <Engine/Core/Transform2D.hpp>
#include <Engine/Core/Transform3D.hpp>
#include <Engine/Events/EventController.hpp>
#include <Engine/Events/IEventOnEditable.hpp>


Transform2D::Transform2D(std::unique_ptr<ITransform>& other)
{
    SetUUID(other->GetUUID());
    SetActive(other->GetActive());
    gameObject = other->gameObject;

    if (Transform2D* ptr2d = dynamic_cast<Transform2D*>(other.get())) {
        pos = ptr2d->pos;
        size = ptr2d->size;

        anchor.Maximum = ptr2d->anchor.Maximum;
        anchor.Minimum = ptr2d->anchor.Minimum;

        rotation = ptr2d->rotation;

        pivot = ptr2d->pivot;
    }

    else if (Transform3D* ptr3d = dynamic_cast<Transform3D*>(other.get())) {
        pos.x = ptr3d->pos.x;
        pos.y = ptr3d->pos.y;

        size.x = ptr3d->size.x;
        size.y = ptr3d->size.y;

        rotation = ptr3d->rotation.z;

        pivot.x = ptr3d->pivot.x;
        pivot.y = ptr3d->pivot.y;
    }
}

void Transform2D::SetPosition(Vector3 const& p, Type type)
{
    SetPosition(Vector2(p), type);
}

void Transform2D::SetPosition(Vector2 const& p, Type type)
{
    Vector2 D, NewPos, delta;
    Vector2 d{ Vector2::MultiplyTermWise(size, pivot) };

    if (type == Type::Local) {
        D = GetParentGlobalPositionByAnchor();
    }

    NewPos = D + p - d;

    delta = NewPos - pos;
    pos = NewPos;
    
    if (!delta.IsZero()) {
        ShiftPoses(delta);
        EditData data;
        data.state = EditData::Move;
        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform2D::SetX(float x, Type type)
{
    float d{ size.x * pivot.x }, D{ 0 }, NewPos{ 0 }, delta{ 0 };

    if (type == Type::Local) {
        D = GetParentGlobalPositionByAnchor().x;
    }

    NewPos = D + x - d;

    delta = NewPos - pos.x;
    pos.x = NewPos;

    if (delta != 0){
        ShiftPoses({ delta, 0 });
        EditData data;
        data.state = EditData::Move;
        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform2D::SetY(float y, Type type)
{
    float d{ size.y * pivot.y }, D{ 0 }, NewPos{ 0 }, delta{ 0 };

    if (type == Type::Local) {
        D = GetParentGlobalPositionByAnchor().y;
    }

    NewPos = D + y - d;

    delta = NewPos - pos.y;
    pos.y = NewPos;

    if (delta != 0){
        ShiftPoses({ 0, delta });
        EditData data;
        data.state = EditData::Move;
        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform2D::SetZ(float z, Type type)
{
    // empty for 2d
}

void Transform2D::SetLocalPosition3D(Vector3 const& p)
{
    SetPosition(p, Type::Local);
}

void Transform2D::SetLocalPosition(Vector2 const& p)
{
    SetPosition(p, Type::Local);
}

void Transform2D::SetLocalX(float x)
{
    SetX(x, Type::Local);
}

void Transform2D::SetLocalY(float y)
{
    SetY(y, Type::Local);
}

void Transform2D::SetLocalZ(float z)
{
    // empty for 2d
}

void Transform2D::SetGlobalPosition(Vector3 const& p)
{
    SetPosition(p, Type::Global);
}

void Transform2D::SetGlobalPosition(Vector2 const& p)
{
    SetPosition(p, Type::Global);
}

void Transform2D::SetGlobalX(float x)
{
    SetX(x, Type::Global);
}

void Transform2D::SetGlobalY(float y)
{
    SetY(y, Type::Global);
}

void Transform2D::SetGlobalZ(float z)
{
    // empty for 2d
}

void Transform2D::SetRotation(float oz) {
    rotation = oz;
}

void Transform2D::SetRotation(Vector3 oxyz) {
    rotation = oxyz.z;
}

void Transform2D::SetBorderPosition(Vector2 const& p, Type type, Point your_point, Point parent_point)
{
    Vector2 tl, ds;
    switch (your_point)
    {
    case Transform2D::Point::LU:
        ds = pos - p;
        tl = p;
        break;
    case Transform2D::Point::CU:
        ds = p - pos;
        ds.y *= -1;
        ds.x = 0;
        tl = Vector2(pos.x, p.y);
        break;
    case Transform2D::Point::RU:
        ds = p - pos - Vector2(size.x, 0);
        ds.y *= -1;
        tl = Vector2(pos.x, p.y);
        break;
    case Transform2D::Point::LC:
        ds = p - pos;
        ds.y = 0;
        ds.x *= -1;
        tl = Vector2(p.x, pos.y);
        break;
    case Transform2D::Point::CC:
        break;
    case Transform2D::Point::RC:
        ds = p - pos - size;
        ds.y = 0;
        tl = pos;
        break;
    case Transform2D::Point::LD:
        ds = p - pos - Vector2(0, size.y);
        ds.x *= -1;
        tl = Vector2(p.x, pos.y);
        break;
    case Transform2D::Point::CD:
        ds = p - pos - size;
        ds.x = 0;
        tl = pos;
        break;
    case Transform2D::Point::RD:
        ds = p - pos - size;
        tl = pos;
        break;
    }

    Vector2 D;

    if (type == Type::Local) {
        D = GetParentGlobalPositionByAnchor();
    }

    Vector2 NewPos = D + tl;
    Vector2 dp{NewPos-pos};

    pos = NewPos;
    size += ds;

    if (!ds.IsZero() || !dp.IsZero()) {
        Shift({dp.x,dp.y,dp.x+ds.x,dp.y+ds.y});
        
        EditData data;
        data.state = EditData::Both;
     
        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform2D::SetGlobalBorderPosition(Vector2 const& p, Point your_point, Point parent_point)
{
    SetBorderPosition(p, Type::Global, your_point, parent_point);
}

void Transform2D::SetLocalBorderPosition(Vector2 const& p, Point your_point, Point parent_point)
{
    SetBorderPosition(p, Type::Local, your_point, parent_point);
}

void Transform2D::SetBorderPosition(Vector3 const& p, Type type, Vector3 your_point)
{
    // not implemented
}

void Transform2D::SetGlobalBorderPosition(Vector3 const& p, Vector3 your_point)
{
    // not implemented
}

void Transform2D::SetLocalBorderPosition(Vector3 const& p, Vector3 your_point)
{
    // not implemented
}

void Transform2D::SetSize3D(Vector3 const& p)
{
    SetSize(Vector2(p));
}

void Transform2D::SetSize(Vector2 const& NewSize)
{
    Vector2 d{Vector2::MultiplyTermWise(size - NewSize, pivot)};

    Rect shift;
    shift.left = d.x;
    shift.top = d.y;
    shift.right = shift.left + NewSize.x - size.x;
    shift.bottom = shift.top + NewSize.y - size.y;

    size = NewSize;
    pos += d;

    if (shift.left || shift.top || shift.right || shift.bottom) {
        Shift(shift);
        EditData data;
        data.state = EditData::Both;
        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}   

void Transform2D::SetWidth(float x)
{
    float d = (size.x - x) * pivot.x;

    Rect shift;
    shift.left = d;
    shift.top = 0;
    shift.right = shift.left + x - size.x;
    shift.bottom = 0;

    size.x = x;
    pos.x += d;

    if (shift.left || shift.right) {
        Shift(shift);
        EditData data;
        data.state = EditData::Both;
        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform2D::SetHeight(float y)
{
    float d = (size.y - y) * pivot.y;

    Rect shift;
    shift.left = 0;
    shift.top = d;
    shift.right = 0;
    shift.bottom = shift.top + y - size.y;

    size.y = y;
    pos.y += d;

    if (shift.top || shift.bottom) {
        Shift(shift);
        EditData data;
        data.state = EditData::Both;
        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform2D::SetDepth(float z)
{
    // empty for 2d
}

void Transform2D::SetAnchor(float x_min, float y_min, float x_max, float y_max)
{
    anchor.Minimum = { x_min, y_min };
    anchor.Maximum = { x_max, y_max };
}

void Transform2D::SetAnchor(float x_min, float y_min, float x_max, float y_max, float z_min, float z_max)
{
    anchor.Minimum = { x_min, y_min };
    anchor.Maximum = { x_max, y_max };
}

void Transform2D::SetAnchorMin(float x, float y)
{
    anchor.Minimum = { x, y };
}

void Transform2D::SetAnchorMax(float x, float y)
{
    anchor.Maximum = { x, y };
}

void Transform2D::SetAnchorMin(float x, float y, float z)
{
    anchor.Minimum = { x, y };
}

void Transform2D::SetAnchorMax(float x, float y, float z)
{
    anchor.Maximum = { x, y };
}

void Transform2D::SetAnchorMinX(float x)
{
    anchor.Minimum.x = x;
}

void Transform2D::SetAnchorMinY(float y)
{
    anchor.Minimum.y = y;
}

void Transform2D::SetAnchorMinZ(float z)
{
    // empty for 2d
}

void Transform2D::SetAnchorMaxX(float x)
{
    anchor.Maximum.x = x;
}

void Transform2D::SetAnchorMaxY(float y)
{
    anchor.Maximum.y = y;
}

void Transform2D::SetAnchorMaxZ(float z)
{
    // empty for 2d
}

void Transform2D::SetLeftByAnchor(float left)
{
    float old_x = pos.x;

    if (GetGameObject()->HasParent()) {
        auto& parentTransform = GetGameObject()->GetParent().lock()->transform;
        float newLeft = parentTransform->GetRawX() + parentTransform->GetRawW() * anchor.Minimum.x + left;
        float delta = newLeft - pos.x;
        pos.x = newLeft;
        size.x -= delta;
    }
    else {
        float delta = left - pos.x;
        pos.x = left;
        size.x -= delta;
    }
    
    Rect shift;
    shift.left = pos.x - old_x;
    shift.top = 0;
    shift.right = 0;
    shift.bottom = 0;

    if (shift.left || shift.top || shift.right || shift.bottom) {
        Shift(shift);
        EditData data;
        data.state = EditData::Both;

        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform2D::SetTopByAnchor(float top)
{
    float old_y = pos.y;

    if (GetGameObject()->HasParent()) {
        auto& parentTransform = GetGameObject()->GetParent().lock()->transform;
        float newTop = parentTransform->GetRawY() + parentTransform->GetRawH() * anchor.Minimum.y + top;
        float delta = newTop - pos.y;
        pos.y = newTop;
        size.y -= delta;
    }
    else {
        float delta = top - pos.y;
        pos.y = top;
        size.y -= delta;
    }
    
    Rect shift;
    shift.left = 0;
    shift.top = pos.y - old_y;
    shift.right = 0;
    shift.bottom = 0;

    if (shift.left || shift.top || shift.right || shift.bottom) {
        Shift(shift);
        EditData data;
        data.state = EditData::Both;

        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform2D::SetRightByAnchor(float right)
{
    float old_x = size.x;
    if (GetGameObject()->HasParent()) {
        auto& parentTransform = GetGameObject()->GetParent().lock()->transform;
        float newRight = parentTransform->GetRawX() + parentTransform->GetRawW() * anchor.Maximum.x + right;
        size.x = newRight - pos.x;
    }
    else{
        size.x = right - pos.x;
    }
    
    Rect shift;
    shift.left = 0;
    shift.top = 0;
    shift.right = size.x - old_x;
    shift.bottom = 0;

    if (shift.left || shift.top || shift.right || shift.bottom) {
        Shift(shift);
        EditData data;
        data.state = EditData::Resize;

        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform2D::SetBottomByAnchor(float bottom)
{
    float old_y = size.y;

    if (GetGameObject()->HasParent()) {
        auto& parentTransform = GetGameObject()->GetParent().lock()->transform;
        float newBottom = parentTransform->GetRawY() + parentTransform->GetRawH() * anchor.Maximum.y + bottom;
        size.y = newBottom - pos.y;
    }
    else {
        size.y = bottom - pos.y;
    }

    Rect shift;
    shift.left = 0;
    shift.top = 0;
    shift.right = 0;
    shift.bottom = size.y - old_y;
    
    if (shift.left || shift.top || shift.right || shift.bottom) {
        Shift(shift);
        EditData data;
        data.state = EditData::Resize;

        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform2D::SetXByPivot(float x)
{
    float d{ 0 }, D{ 0 }, NewPos{ 0 }, delta{ 0 };

    d = size.x * pivot.x; // наш центр по пивоту

    if (GetGameObject()->HasParent()) {
        auto& Transform2D = GetGameObject()->GetParent().lock()->transform;
        D = Transform2D->GetRawX() + Transform2D->GetRawW() * (anchor.Minimum.x + anchor.Maximum.x) / 2; // центр по якорям
    }

    NewPos = D + x - d;

    delta = NewPos - pos.x;
    pos.x = NewPos;

    if (delta != 0) {
        ShiftPoses({ delta, 0 });
        EditData data;
        data.state = EditData::Move;
        
        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform2D::SetYByPivot(float y)
{
    float d{ 0 }, D{ 0 }, NewPos{ 0 }, delta{ 0 };

    d = size.y * pivot.y; // наш центер по пивоту

    if (GetGameObject()->HasParent()) {
        auto& Transform2D = GetGameObject()->GetParent().lock()->transform;
        D = Transform2D->GetRawY() + Transform2D->GetRawH() * (anchor.Minimum.y + anchor.Maximum.y) / 2; // центер по якорям
    }

    NewPos = D + y - d;

    delta = NewPos - pos.y;
    pos.y = NewPos;

    if (delta != 0) {
        ShiftPoses({ 0, delta });
        EditData data;
        data.state = EditData::Move;

        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform2D::SetZByPivot(float z)
{
    // empty for 2d
}

void Transform2D::SetWidthByPivot(float width)
{
    float d{size.x * pivot.x - width * pivot.x};

    Rect shift;
    shift.left = d;
    shift.top = 0;
    shift.right = shift.left + width - size.x;
    shift.bottom = 0;

    size.x = width;
    pos.x += d;

    if (shift.left || shift.top || shift.right || shift.bottom) {
        Shift(shift);
        EditData data;
        data.state = EditData::Both;

        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform2D::SetHeightByPivot(float height)
{
    float d{ size.y * pivot.y - height * pivot.y };

    Rect shift;
    shift.left = 0;
    shift.top = d;
    shift.right = 0;
    shift.bottom = shift.top + height - size.y;

    size.y = height;
    pos.y += d;

    if (shift.left || shift.top || shift.right || shift.bottom) {
        Shift(shift);
        EditData data;
        data.state = EditData::Both;

        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform2D::SetDepthByPivot(float depth)
{
    // empty for 2d
}

float Transform2D::GetLeftByAnchor() const 
{
    if (GetGameObject()->HasParent()) {
        auto& parentTransform = GetGameObject()->GetParent().lock()->transform;
        return pos.x - parentTransform->GetRawX() - parentTransform->GetRawW() * anchor.Minimum.x;
    }

    return pos.x;
}

float Transform2D::GetTopByAnchor() const
{
    if (GetGameObject()->HasParent()) {
        auto& parentTransform = GetGameObject()->GetParent().lock()->transform;
        return pos.y - parentTransform->GetRawY() - parentTransform->GetRawH() * anchor.Minimum.y;
    }

    return pos.y;
}

float Transform2D::GetRightByAnchor() const
{
    if (GetGameObject()->HasParent()) {
        auto& parentTransform = GetGameObject()->GetParent().lock()->transform;
        return pos.x + size.x - parentTransform->GetRawX() - parentTransform->GetRawW() * anchor.Maximum.x;
    }

    return pos.x + size.x;
}

float Transform2D::GetBottomByAnchor() const
{
    if (GetGameObject()->HasParent()) {
        auto& parentTransform = GetGameObject()->GetParent().lock()->transform;
        return pos.y + size.y - parentTransform->GetRawY() - parentTransform->GetRawH() * anchor.Maximum.y;
    }

    return pos.y + size.y;
}

float Transform2D::GetXByPivot() const
{
    float D{ 0 };

    float d = size.x * pivot.x; // наш центр по пивоту

    if (GetGameObject()->HasParent()) {
        auto& Transform2D = GetGameObject()->GetParent().lock()->transform;
        D = Transform2D->GetRawX() + Transform2D->GetRawW() * (anchor.Minimum.x + anchor.Maximum.x) / 2; // центр по якорям
    }

    return pos.x - D + d;
}

float Transform2D::GetYByPivot() const
{
    float D{ 0 };

    float d = size.y * pivot.y; // наш центр по пивоту

    if (GetGameObject()->HasParent()) {
        auto& Transform2D = GetGameObject()->GetParent().lock()->transform;
        D = Transform2D->GetRawY() + Transform2D->GetRawH() * (anchor.Minimum.y + anchor.Maximum.y) / 2; // центр по якорям
    }

    return pos.y - D + d;
}

float Transform2D::GetZByPivot() const
{
    return 0.0f;
}

void Transform2D::Move(Vector3 const& p)
{
    Move(Vector2(p));
}

void Transform2D::Move(Vector2 const& p)
{
    pos += p;
    if (!p.IsZero()) {
        ShiftPoses(p);
        EditData data;
        data.state = EditData::Move;
        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform2D::MoveX(float x)
{
    Move({ x,0 });
}

void Transform2D::MoveY(float y)
{
    Move({ 0,y });
}

void Transform2D::MoveZ(float z)
{
    // empty for 2d
}

Vector3 Transform2D::GetParentGlobalPosition3DByAnchor() const
{
    if (!GetGameObject()->HasParent()) return 0;
    auto parent = GetGameObject()->GetParent().lock();
    auto raw_pos = parent->transform->GetRawXYZ();
    auto raw_size = parent->transform->GetRawWHD();
    auto raw_anchor = anchor.Center();
    return raw_pos + Vector3::MultiplyTermWise(raw_size, Vector3(raw_anchor, 0.5f));
}

Vector2 Transform2D::GetParentGlobalPositionByAnchor() const
{
    if (!GetGameObject()->HasParent()) return 0;
    auto parent = GetGameObject()->GetParent().lock();
    auto raw_pos = parent->transform->GetRawXY();
    auto raw_size = parent->transform->GetRawWH();
    auto raw_anchor = anchor.Center();
    return raw_pos + Vector2::MultiplyTermWise(raw_size, raw_anchor);
}

Vector3 Transform2D::GetPosition3D(Type type) const
{
    return Vector3(GetPosition(type));
}

Vector2 Transform2D::GetPosition(Type type) const
{
    Vector2 D, k, p;
    Vector2 d{ Vector2::MultiplyTermWise(size, pivot) };

    if (type == Type::Local) {
        D = GetParentGlobalPositionByAnchor();
    }

    k = pos - D;
    p = k + d;

    return p;
}

float Transform2D::GetX(Type type) const
{
    float NewPos{ pos.x + size.x * pivot.x };

    if (type == Type::Local) NewPos -= GetParentGlobalPositionByAnchor().x;
    return NewPos;
}

float Transform2D::GetY(Type type) const
{
    float NewPos{ pos.y + size.y * pivot.y };

    if (type == Type::Local) NewPos -= GetParentGlobalPositionByAnchor().y;
    return NewPos;
}

float Transform2D::GetZ(Type type) const
{
    return 0.0f;
}

Vector3 Transform2D::GetLocalPosition3D() const
{
    return Vector3(GetLocalPosition());
}

Vector2 Transform2D::GetLocalPosition() const
{
    return GetPosition(Type::Local);
}

float Transform2D::GetLocalX() const
{
    return GetX(Type::Local);
}

float Transform2D::GetLocalY() const
{
    return GetY(Type::Local);
}

float Transform2D::GetLocalZ() const
{
    return 0.0f;
}

Vector3 Transform2D::GetGlobalPosition3D() const
{
    return Vector3(GetGlobalPosition());
}

Vector2 Transform2D::GetGlobalPosition() const
{
    return GetPosition(Type::Global);
}

float Transform2D::GetGlobalX() const
{
    return GetX(Type::Global);
}

float Transform2D::GetGlobalY() const
{
    return GetY(Type::Global);
}

float Transform2D::GetGlobalZ() const
{
    return 0.0f;
}

float Transform2D::GetRotation() const
{
    return rotation;
}

Vector3 Transform2D::GetRotation3D() const
{
    return Vector3(0, 0, rotation);
}


Vector3 Transform2D::GetSize3D() const
{
    return Vector3(size);
}

Vector2 Transform2D::GetSize() const
{
    return size;
}

float Transform2D::GetWidth() const
{
    return size.x;
}

float Transform2D::GetHeight() const
{
    return size.y;
}

float Transform2D::GetDepth() const
{
    return 0.0f;
}

Vector3 Transform2D::GetAnchorMin3D() const
{
    return Vector3(anchor.Minimum, 0.5f);
}

Vector3 Transform2D::GetAnchorMax3D() const
{
    return Vector3(anchor.Maximum, 0.5f);
}

Vector2 Transform2D::GetAnchorMin() const
{
    return anchor.Minimum;
}

Vector2 Transform2D::GetAnchorMax() const
{
    return anchor.Maximum;
}

float Transform2D::GetAnchorMinX() const
{
    return anchor.Minimum.x;
}

float Transform2D::GetAnchorMinY() const
{
    return anchor.Minimum.y;
}

float Transform2D::GetAnchorMinZ() const
{
    return 0.5f;
}

float Transform2D::GetAnchorMaxX() const
{
    return anchor.Maximum.x;
}

float Transform2D::GetAnchorMaxY() const
{
    return anchor.Maximum.y;
}

float Transform2D::GetAnchorMaxZ() const
{
    return 0.5f;
}

bool Transform2D::Contains(Vector2 const& p) const
{
    return p.x >= pos.x && p.y >= pos.y && p.x <= pos.x + size.x && p.y <= pos.y + size.y;
}

bool Transform2D::Contains(Vector3 const& p) const // ???
{
    return p.x >= pos.x && p.y >= pos.y && p.x <= pos.x + size.x && p.y <= pos.y + size.y;
}

Rect Transform2D::GetRect() const
{
    return { pos.x, pos.y, pos.x + size.x, pos.y + size.y };
}

Cube Transform2D::GetCube() const
{
    return Cube(pos.x, pos.y, pos.x + size.x, pos.y + size.y, 0.f, 0.f);
}

void Transform2D::AddRawXY(Vector2 const& add)
{
    pos += add;
}

void Transform2D::AddRawXYZ(Vector3 const& add)
{
    pos += add;
}

void Transform2D::AddRawWH(Vector2 const& add)
{
    size += add;
}

void Transform2D::AddRawWHD(Vector3 const& add)
{
    size += add;
}

Vector2 Transform2D::GetRawXY() const
{
    return pos;
}

Vector3 Transform2D::GetRawXYZ() const
{
    return Vector3(pos);
}

float Transform2D::GetRawX() const
{
    return pos.x;
}

float Transform2D::GetRawY() const
{
    return pos.y;
}

float Transform2D::GetRawZ() const
{
    return 0.0f;
}

Vector2 Transform2D::GetRawWH() const
{
    return size;
}

Vector3 Transform2D::GetRawWHD() const
{
    return Vector3(size);
}

float Transform2D::GetRawW() const
{
    return size.x;
}

float Transform2D::GetRawH() const
{
    return size.y;
}

float Transform2D::GetRawD() const
{
    return 0.0f;
}

Anchor2D Transform2D::GetRawAnchor2D()
{
    return anchor;
}

Anchor3D Transform2D::GetRawAnchor3D()
{
    return Anchor3D(Vector3(anchor.Minimum), Vector3(anchor.Maximum));
}

void Transform2D::ShiftPoses(Vector2 d)
{
    for (auto i : GetGameObject()->GetChildren()) {
        ShiftPoses(i->transform, d);
    }
    isTransformUpdated = true;
}

void Transform2D::ShiftPoses(std::unique_ptr<ITransform>& t, Vector2 d)
{
    if (d.IsZero()) return;
    t->AddRawXY(d);
    for (auto i : t->GetGameObject()->GetChildren()) {
        ShiftPoses(i->transform, d);
    }
}

void Transform2D::Shift(Rect r)
{
    for (auto i : GetGameObject()->GetChildren()) {
        Shift(i->transform, r);
    }
    isTransformUpdated = true;
}

void Transform2D::Shift(std::unique_ptr<ITransform>& t, Rect r)
{
    if (r.IsZero()) return;
    auto other_anchor = t->GetRawAnchor2D();
    Vector2 size { r.Minus().MultiplyTermWise(other_anchor.Minus()) };
    
    r.left  *= 1 - other_anchor.Minimum.x;
    r.top   *= 1 - other_anchor.Minimum.y;
    r.right *= other_anchor.Minimum.x;
    r.bottom *= other_anchor.Minimum.y;
    Vector2 delta = {r.left+r.right, r.top+r.bottom};

    t->AddRawWH(size);
    t->AddRawXY(delta);

    for (auto i : t->GetGameObject()->GetChildren()) {
        Shift(i->transform, { delta, delta + size });
    }
}

