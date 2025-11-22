#include <Engine/Core/GameObject.hpp>
#include <Engine/Core/Transform3D.hpp>
#include <Engine/Core/Transform2D.hpp>
#include <Engine/Events/EventController.hpp>
#include <Engine/Events/IEventOnEditable.hpp>

Transform3D::Transform3D(std::unique_ptr<ITransform>& other)
{
    SetUUID(other->GetUUID());
    SetActive(other->GetActive());
    gameObject = other->gameObject;

    if (Transform2D* ptr2d = dynamic_cast<Transform2D*>(other.get())) {
        pos = ptr2d->pos;
        size = ptr2d->size;
        rotation = Vector3(ptr2d->rotation);
        pivot = ptr2d->pivot;
    }

    else if (Transform3D* ptr3d = dynamic_cast<Transform3D*>(other.get())) {
        pos = ptr3d->pos;
        size = ptr3d->size;
        rotation = ptr3d->rotation;
        pivot = ptr3d->pivot;
    }

}

void Transform3D::SetPosition(Vector3 const& p, Type type)
{
    Vector3 D, NewPos, delta;
    Vector3 d{ Vector3::MultiplyTermWise(size, pivot) };

    if (type == Type::Local) {
        D = GetParentGlobalPosition3DByAnchor();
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

void Transform3D::SetPosition(Vector2 const& p, Type type)
{
    Vector2 D, NewPos;
    Vector3 delta;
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

void Transform3D::SetX(float x, Type type)
{
    float d{ size.x * pivot.x }, D{ 0 }, NewPos{ 0 }, delta{ 0 };

    if (type == Type::Local) {
        D = GetParentGlobalPosition3DByAnchor().x;
    }

    NewPos = D + x - d;

    delta = NewPos - pos.x;
    pos.x = NewPos;

    if (delta != 0) {
        ShiftPoses({ delta, 0, 0 });
        EditData data;
        data.state = EditData::Move;
        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform3D::SetY(float y, Type type)
{
    float d{ size.y * pivot.y }, D{ 0 }, NewPos{ 0 }, delta{ 0 };

    if (type == Type::Local) {
        D = GetParentGlobalPosition3DByAnchor().y;
    }

    NewPos = D + y - d;

    delta = NewPos - pos.y;
    pos.y = NewPos;

    if (delta != 0) {
        ShiftPoses({ 0, delta, 0 });
        EditData data;
        data.state = EditData::Move;
        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform3D::SetZ(float z, Type type)
{
    float d{ size.z * pivot.z }, D{ 0 }, NewPos{ 0 }, delta{ 0 };

    if (type == Type::Local) {
        D = GetParentGlobalPosition3DByAnchor().z;
    }

    NewPos = D + z - d;

    delta = NewPos - pos.z;
    pos.z = NewPos;

    if (delta != 0) {
        ShiftPoses({ 0, 0, delta });
        EditData data;
        data.state = EditData::Move;
        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform3D::SetLocalPosition3D(Vector3 const& p)
{
    SetPosition(p, Type::Local);
}

void Transform3D::SetLocalPosition(Vector2 const& p)
{
    SetPosition(p, Type::Local);
}

void Transform3D::SetLocalX(float x)
{
    SetX(x, Type::Local);
}

void Transform3D::SetLocalY(float y)
{
    SetY(y, Type::Local);
}

void Transform3D::SetLocalZ(float z)
{
    SetZ(z, Type::Local);
}

void Transform3D::SetGlobalPosition(Vector3 const& p)
{
    SetPosition(p, Type::Global);
}

void Transform3D::SetGlobalPosition(Vector2 const& p)
{
    SetPosition(p, Type::Global);
}

void Transform3D::SetGlobalX(float x)
{
    SetX(x, Type::Global);
}

void Transform3D::SetGlobalY(float y)
{
    SetY(y, Type::Global);
}

void Transform3D::SetGlobalZ(float z)
{
    SetZ(z, Type::Global);
}

void Transform3D::SetRotation(float oz) {
    rotation = Vector3(0, 0, oz);
}

void Transform3D::SetRotation(Vector3 oxyz) {
    rotation = oxyz;
}

void Transform3D::SetBorderPosition(Vector2 const& p, Type type, Point your_point, Point parent_point)
{
    // not implemented
     
    
    //Vector2 tl, ds;
    //switch (your_point)
    //{
    //case Transform3D::Point::LU:
    //    ds = pos - p;
    //    tl = p;
    //    break;
    //case Transform3D::Point::CU:
    //    ds = p - pos;
    //    ds.y *= -1;
    //    ds.x = 0;
    //    tl = Vector2(pos.x, p.y);
    //    break;
    //case Transform3D::Point::RU:
    //    ds = p - pos - Vector2(size.x, 0);
    //    ds.y *= -1;
    //    tl = Vector2(pos.x, p.y);
    //    break;
    //case Transform3D::Point::LC:
    //    ds = p - pos;
    //    ds.y = 0;
    //    ds.x *= -1;
    //    tl = Vector2(p.x, pos.y);
    //    break;
    //case Transform3D::Point::CC:
    //    break;
    //case Transform3D::Point::RC:
    //    ds = p - pos - size;
    //    ds.y = 0;
    //    tl = pos;
    //    break;
    //case Transform3D::Point::LD:
    //    ds = p - pos - Vector2(0, size.y);
    //    ds.x *= -1;
    //    tl = Vector2(p.x, pos.y);
    //    break;
    //case Transform3D::Point::CD:
    //    ds = p - pos - size;
    //    ds.x = 0;
    //    tl = pos;
    //    break;
    //case Transform3D::Point::RD:
    //    ds = p - pos - size;
    //    tl = pos;
    //    break;
    //}
    //
    //Vector2 D;
    //
    //if (type == Type::Local) {
    //    if (GetGameObject()->HasParent()) {
    //        D = GetGameObject()->GetParent().lock()->transform->GetGlobalPosition();
    //    }
    //}
    //
    //Vector2 NewPos = D + tl;
    //Vector2 dp{ NewPos - pos };
    //
    //pos = NewPos;
    //size += ds;
    //
    //if (!ds.IsZero() || !dp.IsZero()) {
    //    Shift({ dp.x,dp.y,dp.x + ds.x,dp.y + ds.y });
    //
    //    EditData data;
    //    data.state = EditData::Both;
    //
    //    EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    //}
}

void Transform3D::SetGlobalBorderPosition(Vector2 const& p, Point your_point, Point parent_point)
{
    SetBorderPosition(p, Type::Global, your_point, parent_point);
}

void Transform3D::SetLocalBorderPosition(Vector2 const& p, Point your_point, Point parent_point)
{
    SetBorderPosition(p, Type::Local, your_point, parent_point);
}

void Transform3D::SetBorderPosition(Vector3 const& p, Type type, Vector3 your_point)
{
    // not implemented
}

void Transform3D::SetGlobalBorderPosition(Vector3 const& p, Vector3 your_point)
{
    // not implemented
}

void Transform3D::SetLocalBorderPosition(Vector3 const& p, Vector3 your_point)
{
    // not implemented
}

void Transform3D::SetSize3D(Vector3 const& p)
{
    Vector3 d{ Vector3::MultiplyTermWise(size - p, pivot) };

    Cube shift;
    shift.left = d.x;
    shift.top = d.y;
    shift.back = d.z;
    shift.right = shift.left + p.x - size.x;
    shift.bottom = shift.top + p.y - size.y;
    shift.front = shift.back + p.z - size.z;

    size = p;
    pos += d;

    if (shift.left || shift.top || shift.right || shift.bottom || shift.back || shift.front) {
        Shift(shift);
        EditData data;
        data.state = EditData::Both;
        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform3D::SetSize(Vector2 const& p)
{
    SetSize(Vector3(p));
}

void Transform3D::SetWidth(float x)
{
    float d = (size.x - x) * pivot.x;

    Cube shift;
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

void Transform3D::SetHeight(float y)
{
    float d = (size.y - y) * pivot.y;

    Cube shift;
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

void Transform3D::SetDepth(float z)
{
    float d = (size.z - z) * pivot.z;

    Cube shift;
    shift.left = 0;
    shift.top = 0;
    shift.back = d;
    shift.right = 0;
    shift.bottom = 0;
    shift.front = shift.back + z - size.z;

    size.z = z;
    pos.z += d;

    if (shift.back || shift.front) {
        Shift(shift);
        EditData data;
        data.state = EditData::Both;
        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform3D::SetAnchor(float x_min, float y_min, float x_max, float y_max)
{
    anchor.Minimum.x = x_min;
    anchor.Minimum.y = y_min;
    anchor.Maximum.x = x_max;
    anchor.Maximum.y = y_max;
}

void Transform3D::SetAnchor(float x_min, float y_min, float x_max, float y_max, float z_min, float z_max)
{
    anchor.Minimum = { x_min, y_min, z_min };
    anchor.Maximum = { x_max, y_max, z_max };
}

void Transform3D::SetAnchorMin(float x, float y)
{
    anchor.Minimum.x = x;
    anchor.Minimum.y = y;
}

void Transform3D::SetAnchorMax(float x, float y)
{
    anchor.Maximum.x = x;
    anchor.Maximum.y = y;
}

void Transform3D::SetAnchorMin(float x, float y, float z)
{
    anchor.Minimum = { x, y, z };
}

void Transform3D::SetAnchorMax(float x, float y, float z)
{
    anchor.Maximum = { x, y, z };
}

void Transform3D::SetAnchorMinX(float x)
{
    anchor.Minimum.x = x;
}

void Transform3D::SetAnchorMinY(float y)
{
    anchor.Minimum.y = y;
}

void Transform3D::SetAnchorMinZ(float z)
{
    anchor.Minimum.z = z;
}

void Transform3D::SetAnchorMaxX(float x)
{
    anchor.Maximum.x = x;
}

void Transform3D::SetAnchorMaxY(float y)
{
    anchor.Maximum.y = y;
}

void Transform3D::SetAnchorMaxZ(float z)
{
    anchor.Maximum.z = z;
}

void Transform3D::SetLeftByAnchor(float left)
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

    Cube shift;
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

void Transform3D::SetTopByAnchor(float top)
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

    Cube shift;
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

void Transform3D::SetRightByAnchor(float right)
{
    float old_x = size.x;
    if (GetGameObject()->HasParent()) {
        auto& parentTransform = GetGameObject()->GetParent().lock()->transform;
        float newRight = parentTransform->GetRawX() + parentTransform->GetRawW() * anchor.Maximum.x + right;
        size.x = newRight - pos.x;
    }
    else {
        size.x = right - pos.x;
    }

    Cube shift;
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

void Transform3D::SetBottomByAnchor(float bottom)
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

    Cube shift;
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

void Transform3D::SetXByPivot(float x)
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
        ShiftPoses({ delta, 0, 0 });
        EditData data;
        data.state = EditData::Move;

        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform3D::SetYByPivot(float y)
{
    float d{ 0 }, D{ 0 }, NewPos{ 0 }, delta{ 0 };

    d = size.y * pivot.y; // наш центр по пивоту

    if (GetGameObject()->HasParent()) {
        auto& Transform2D = GetGameObject()->GetParent().lock()->transform;
        D = Transform2D->GetRawY() + Transform2D->GetRawH() * (anchor.Minimum.y + anchor.Maximum.y) / 2; // центр по якорям
    }

    NewPos = D + y - d;

    delta = NewPos - pos.y;
    pos.y = NewPos;

    if (delta != 0) {
        ShiftPoses({ 0, delta, 0 });
        EditData data;
        data.state = EditData::Move;

        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform3D::SetZByPivot(float z)
{
    float d{ 0 }, D{ 0 }, NewPos{ 0 }, delta{ 0 };

    d = size.z * pivot.z;

    if (GetGameObject()->HasParent()) {
        auto& Transform2D = GetGameObject()->GetParent().lock()->transform;
        D = Transform2D->GetRawZ() + Transform2D->GetRawD() * (anchor.Minimum.z + anchor.Maximum.z) / 2;
    }

    NewPos = D + z - d;

    delta = NewPos - pos.z;
    pos.z = NewPos;

    if (delta != 0) {
        ShiftPoses({ 0, 0, delta});
        EditData data;
        data.state = EditData::Move;

        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform3D::SetWidthByPivot(float width)
{
    float d{ size.x * pivot.x - width * pivot.x };

    Cube shift;
    shift.left = d;
    shift.top = 0;
    shift.right = shift.left + width - size.x;
    shift.bottom = 0;

    size.x = width;
    pos.x += d;

    if (shift.left || shift.right) {
        Shift(shift);
        EditData data;
        data.state = EditData::Both;

        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform3D::SetHeightByPivot(float height)
{
    float d{ size.y * pivot.y - height * pivot.y };

    Cube shift;
    shift.left = 0;
    shift.top = d;
    shift.right = 0;
    shift.bottom = shift.top + height - size.y;

    size.y = height;
    pos.y += d;

    if (shift.top || shift.bottom) {
        Shift(shift);
        EditData data;
        data.state = EditData::Both;

        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform3D::SetDepthByPivot(float depth)
{
    float d{ size.z * pivot.z - depth * pivot.z };

    Cube shift;
    shift.left = 0;
    shift.top = 0;
    shift.right = 0;
    shift.bottom = 0;
    shift.back = d;
    shift.front = shift.back + depth - size.z;

    size.z = depth;
    pos.z += d;

    if (shift.back || shift.front) {
        Shift(shift);
        EditData data;
        data.state = EditData::Both;

        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

float Transform3D::GetLeftByAnchor() const
{
    if (GetGameObject()->HasParent()) {
        auto& parentTransform = GetGameObject()->GetParent().lock()->transform;
        return pos.x - parentTransform->GetRawX() - parentTransform->GetRawW() * anchor.Minimum.x;
    }

    return pos.x;
}

float Transform3D::GetTopByAnchor() const
{
    if (GetGameObject()->HasParent()) {
        auto& parentTransform = GetGameObject()->GetParent().lock()->transform;
        return pos.y - parentTransform->GetRawY() - parentTransform->GetRawH() * anchor.Minimum.y;
    }

    return pos.y;
}

float Transform3D::GetRightByAnchor() const
{
    if (GetGameObject()->HasParent()) {
        auto& parentTransform = GetGameObject()->GetParent().lock()->transform;
        return pos.x + size.x - parentTransform->GetRawX() - parentTransform->GetRawW() * anchor.Maximum.x;
    }

    return pos.x + size.x;
}

float Transform3D::GetBottomByAnchor() const
{
    if (GetGameObject()->HasParent()) {
        auto& parentTransform = GetGameObject()->GetParent().lock()->transform;
        return pos.y + size.y - parentTransform->GetRawY() - parentTransform->GetRawH() * anchor.Maximum.y;
    }

    return pos.y + size.y;
}

float Transform3D::GetXByPivot() const
{
    float D{ 0 };

    float d = size.x * pivot.x; // наш центр по пивоту

    if (GetGameObject()->HasParent()) {
        auto& Transform2D = GetGameObject()->GetParent().lock()->transform;
        D = Transform2D->GetRawX() + Transform2D->GetRawW() * (anchor.Minimum.x + anchor.Maximum.x) / 2; // центр по якорям
    }

    return pos.x - D + d;
}

float Transform3D::GetYByPivot() const
{
    float D{ 0 };

    float d = size.y * pivot.y; // наш центр по пивоту

    if (GetGameObject()->HasParent()) {
        auto& Transform2D = GetGameObject()->GetParent().lock()->transform;
        D = Transform2D->GetRawY() + Transform2D->GetRawH() * (anchor.Minimum.y + anchor.Maximum.y) / 2; // центр по якорям
    }

    return pos.y - D + d;
}

float Transform3D::GetZByPivot() const
{
    float D{ 0 };

    float d = size.z * pivot.z; // наш центр по пивоту

    if (GetGameObject()->HasParent()) {
        auto& Transform2D = GetGameObject()->GetParent().lock()->transform;
        D = Transform2D->GetRawZ() + Transform2D->GetRawD() * (anchor.Minimum.z + anchor.Maximum.z) / 2; // центр по якорям
    }

    return pos.z - D + d;
}

void Transform3D::Move(Vector3 const& p)
{
    pos += p;
    if (!p.IsZero()) {
        ShiftPoses(p);
        EditData data;
        data.state = EditData::Move;
        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
    }
}

void Transform3D::Move(Vector2 const& p)
{
    Move(Vector3(p));
}

void Transform3D::MoveX(float x)
{
    Move({ x, 0, 0 });
}

void Transform3D::MoveY(float y)
{
    Move({ 0, y, 0 });
}

void Transform3D::MoveZ(float z)
{
    Move({ 0, 0, z });
}

Vector3 Transform3D::GetParentGlobalPosition3DByAnchor() const
{
    if (!GetGameObject()->HasParent()) return 0;
    auto parent = GetGameObject()->GetParent().lock();
    auto raw_pos = parent->transform->GetRawXYZ();
    auto raw_size = parent->transform->GetRawWHD();
    auto raw_anchor = anchor.Center();
    return raw_pos + Vector3::MultiplyTermWise(raw_size, raw_anchor);
}

Vector2 Transform3D::GetParentGlobalPositionByAnchor() const
{
    if (!GetGameObject()->HasParent()) return 0;
    auto parent = GetGameObject()->GetParent().lock();
    auto raw_pos = parent->transform->GetRawXY();
    auto raw_size = parent->transform->GetRawWH();
    auto raw_anchor = anchor.Center();
    return raw_pos + Vector2::MultiplyTermWise(raw_size, Vector2(raw_anchor));
}

Vector3 Transform3D::GetPosition3D(Type type) const
{
    Vector3 D, k, p;
    Vector3 d{ Vector3::MultiplyTermWise(size, pivot) };

    if (type == Type::Local) {
        D = GetParentGlobalPosition3DByAnchor();
    }

    k = pos - D;
    p = k + d;

    return p;
}

Vector2 Transform3D::GetPosition(Type type) const
{
    return Vector2(GetPosition3D(type));
}

float Transform3D::GetX(Type type) const
{
    float NewPos{ pos.x + size.x * pivot.x };

    if (type == Type::Local) NewPos -= GetParentGlobalPosition3DByAnchor().x;
    return NewPos;
}

float Transform3D::GetY(Type type) const
{
    float NewPos{ pos.y + size.y * pivot.y };

    if (type == Type::Local) NewPos -= GetParentGlobalPosition3DByAnchor().y;
    return NewPos;
}

float Transform3D::GetZ(Type type) const
{
    float NewPos{ pos.z + size.z * pivot.z };

    if (type == Type::Local) NewPos -= GetParentGlobalPosition3DByAnchor().z;
    return NewPos;
}

Vector3 Transform3D::GetLocalPosition3D() const
{
    return GetPosition3D(Type::Local);
}

Vector2 Transform3D::GetLocalPosition() const
{
    return GetPosition(Type::Local);
}

float Transform3D::GetLocalX() const
{
    return GetX(Type::Local);
}

float Transform3D::GetLocalY() const
{
    return GetY(Type::Local);
}

float Transform3D::GetLocalZ() const
{
    return 0.0f;
}

Vector3 Transform3D::GetGlobalPosition3D() const
{
    return GetPosition3D(Type::Global);
}

Vector2 Transform3D::GetGlobalPosition() const
{
    return GetPosition(Type::Global);
}

float Transform3D::GetGlobalX() const
{
    return GetX(Type::Global);
}

float Transform3D::GetGlobalY() const
{
    return GetY(Type::Global);
}

float Transform3D::GetGlobalZ() const
{
    return 0.0f;
}

float Transform3D::GetRotation() const
{
    return rotation.z;
}

Vector3 Transform3D::GetRotation3D() const
{
    return rotation;
}


Vector3 Transform3D::GetSize3D() const
{
    return Vector3(size);
}

Vector2 Transform3D::GetSize() const
{
    return size;
}

float Transform3D::GetWidth() const
{
    return size.x;
}

float Transform3D::GetHeight() const
{
    return size.y;
}

float Transform3D::GetDepth() const
{
    return size.z;
}

Vector3 Transform3D::GetAnchorMin3D() const
{
    return anchor.Minimum;
}

Vector3 Transform3D::GetAnchorMax3D() const
{
    return anchor.Minimum;
}

Vector2 Transform3D::GetAnchorMin() const
{
    return anchor.Minimum;
}

Vector2 Transform3D::GetAnchorMax() const
{
    return anchor.Maximum;
}

float Transform3D::GetAnchorMinX() const
{
    return anchor.Minimum.x;
}

float Transform3D::GetAnchorMinY() const
{
    return anchor.Minimum.y;
}

float Transform3D::GetAnchorMinZ() const
{
    return 0.0f;
}

float Transform3D::GetAnchorMaxX() const
{
    return anchor.Maximum.x;
}

float Transform3D::GetAnchorMaxY() const
{
    return anchor.Maximum.y;
}

float Transform3D::GetAnchorMaxZ() const
{
    return 0.0f;
}

bool Transform3D::Contains(Vector2 const& p) const // ???
{
    return p.x >= pos.x && p.y >= pos.y && p.x <= pos.x + size.x && p.y <= pos.y + size.y;
}

bool Transform3D::Contains(Vector3 const& p) const
{
    return 
        p.x >= pos.x && p.y >= pos.y && p.z >= pos.z
        && 
        p.x <= pos.x + size.x && p.y <= pos.y + size.y && p.z <= pos.z + size.z;
}

Rect Transform3D::GetRect() const
{
    return { pos.x, pos.y, pos.x + size.x, pos.y + size.y };
}

Cube Transform3D::GetCube() const
{
    return Cube(pos.x, pos.y, pos.x + size.x, pos.y + size.y, pos.z + size.z, pos.z);
}

void Transform3D::AddRawXY(Vector2 const& add)
{
    pos.x += add.x;
    pos.y += add.y;
}

void Transform3D::AddRawXYZ(Vector3 const& add)
{
    pos += add;
}

void Transform3D::AddRawWH(Vector2 const& add)
{
    size.x += add.x;
    size.y += add.y;
}

void Transform3D::AddRawWHD(Vector3 const& add)
{
    size += add;
}

Vector2 Transform3D::GetRawXY() const
{
    return Vector2(pos);
}

Vector3 Transform3D::GetRawXYZ() const
{
    return pos;
}

float Transform3D::GetRawX() const
{
    return pos.x;
}

float Transform3D::GetRawY() const
{
    return pos.y;
}

float Transform3D::GetRawZ() const
{
    return pos.z;
}

Vector2 Transform3D::GetRawWH() const
{
    return Vector2(size);
}

Vector3 Transform3D::GetRawWHD() const
{
    return size;
}

float Transform3D::GetRawW() const
{
    return size.x;
}

float Transform3D::GetRawH() const
{
    return size.y;
}

float Transform3D::GetRawD() const
{
    return size.z;
}

Anchor2D Transform3D::GetRawAnchor2D()
{
    return Anchor2D(anchor.Minimum, anchor.Maximum);
}

Anchor3D Transform3D::GetRawAnchor3D()
{
    return anchor;
}


void Transform3D::ShiftPoses(Vector3 d)
{
    for (auto i : GetGameObject()->GetChildren()) {
        ShiftPoses(i->transform, d);
    }
    isTransformUpdated = true;
}

void Transform3D::ShiftPoses(std::unique_ptr<ITransform>& t, Vector3 d)
{
    if (d.IsZero()) return;
    t->AddRawXY(d);
    for (auto i : t->GetGameObject()->GetChildren()) {
        ShiftPoses(i->transform, d);
    }
}

void Transform3D::Shift(Cube r)
{
    for (auto i : GetGameObject()->GetChildren()) {
        Shift(i->transform, r);
    }
    isTransformUpdated = true;
}

void Transform3D::Shift(std::unique_ptr<ITransform>& t, Cube r)
{
    if (r.IsZero()) return;
    auto other_anchor = t->GetRawAnchor3D();
    Vector3 size{ r.Minus().MultiplyTermWise(other_anchor.Minus()) };

    r.left *= 1 - other_anchor.Minimum.x;
    r.top *= 1 - other_anchor.Minimum.y;
    r.right *= other_anchor.Minimum.x;
    r.bottom *= other_anchor.Minimum.y;
    Vector3 delta = { r.left + r.right, r.top + r.bottom, r.back + r.front };

    t->AddRawWH(size);
    t->AddRawXY(delta);

    for (auto i : t->GetGameObject()->GetChildren()) {
        Shift(i->transform, { delta, delta + size });
    }
}