#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Events/EventController.hpp>
#include <Engine/Events/IEventOnEditable.hpp>


void Transform::SetPosition(Vector2 const& p, Type type, Point across, Point parent_point)
{
    Vector2 d, D, NewPos, delta;
    switch (across)
    {
    case Transform::Point::LU:
        break;
    case Transform::Point::CU:
        d.x = size.x / 2;
        break;
    case Transform::Point::RU:
        d.x = size.x;
        break;
    case Transform::Point::LC:
        d.y = size.y / 2;
        break;
    case Transform::Point::CC:
        d.y = size.y / 2;
        d.x = size.x / 2;
        break;
    case Transform::Point::RC:
        d.y = size.y / 2;
        d.x = size.x;
        break;
    case Transform::Point::LD:
        d.y = size.y;
        break;
    case Transform::Point::CD:
        d.y = size.y;
        d.x = size.x / 2;
        break;
    case Transform::Point::RD:
        d = size;
        break;
    }

    if (type == Type::Local) {
        if (GetGameObject()->HasParent()) {
            D = GetGameObject()->GetParent().lock()->transform->GetGlobalPosition(parent_point);
        }
    }

    NewPos = D + p - d;

    delta = NewPos - pos;
    pos = NewPos;
    
    if (!delta.IsZero()) {
        ShiftPoses(delta);
        EditData data;
        data.state = EditData::Move;
        //EventController::Execute<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });

        //IEventOnEditable::CallOnEditable(gameObject.lock(), true, IEventOnEditable::State::Move);
        //IEventOnEditable::CallOnEditableChildren(gameObject.lock(), IEventOnEditable::State::Move);
    }
}

void Transform::SetX(float x, Type type, Point across, Point parent_point)
{
    float d{ 0 }, D{ 0 }, NewPos{ 0 }, delta{ 0 };
    switch (across)
    {
    case Transform::Point::LU:
        break;
    case Transform::Point::CU:
        d = size.x / 2;
        break;
    case Transform::Point::RU:
        d = size.x;
        break;
    case Transform::Point::LC:
        break;
    case Transform::Point::CC:
        d = size.x / 2;
        break;
    case Transform::Point::RC:
        d = size.x;
        break;
    case Transform::Point::LD:
        break;
    case Transform::Point::CD:
        d = size.x / 2;
        break;
    case Transform::Point::RD:
        d = size.x;
        break;
    }

    if (type == Type::Local) {
        if (GetGameObject()->HasParent()) {
            D = GetGameObject()->GetParent().lock()->transform->GetGlobalPosition(parent_point).x;
        }
    }

    NewPos = D + x - d;

    delta = NewPos - pos.x;
    pos.x = NewPos;

    if (delta != 0){
        ShiftPoses({ delta, 0 });
        EditData data;
        data.state = EditData::Move;
        //EventController::Execute<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });

        //IEventOnEditable::CallOnEditable(gameObject.lock(), true, IEventOnEditable::State::Move);
        //IEventOnEditable::CallOnEditableChildren(gameObject.lock(), IEventOnEditable::State::Move);
    }
}

void Transform::SetY(float y, Type type, Point across, Point parent_point)
{
    float d{ 0 }, D{ 0 }, NewPos{ 0 }, delta{ 0 };
    switch (across)
    {
    case Transform::Point::LU:
    case Transform::Point::CU:
    case Transform::Point::RU:
        break;
    case Transform::Point::LC:
        d = size.y / 2;
        break;
    case Transform::Point::CC:
        d = size.y / 2;
        break;
    case Transform::Point::RC:
        d = size.y / 2;
        break;
    case Transform::Point::LD:
        d = size.y;
        break;
    case Transform::Point::CD:
        d = size.y;
        break;
    case Transform::Point::RD:
        d = size.y;
        break;
    }

    if (type == Type::Local) {
        if (GetGameObject()->HasParent()) {
            D = GetGameObject()->GetParent().lock()->transform->GetGlobalPosition(parent_point).y;
        }
    }

    NewPos = D + y - d;

    delta = NewPos - pos.y;
    pos.y = NewPos;

    if (delta != 0){
        ShiftPoses({ 0, delta });
        EditData data;
        data.state = EditData::Move;
        //EventController::Execute<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });

        //IEventOnEditable::CallOnEditable(gameObject.lock(), true, IEventOnEditable::State::Move);
        //IEventOnEditable::CallOnEditableChildren(gameObject.lock(), IEventOnEditable::State::Move);
    }
}

void Transform::SetLocalPosition(Vector2 const& p, Point your_point, Point parent_point)
{
    SetPosition(p, Type::Local, your_point, parent_point);
}

void Transform::SetLocalX(float x, Point across, Point parent_point)
{
    SetX(x, Type::Local, across, parent_point);
}

void Transform::SetLocalY(float y, Point across, Point parent_point)
{
    SetY(y, Type::Local, across, parent_point);
}

void Transform::SetGlobalPosition(Vector2 const& p, Point across)
{
    SetPosition(p, Type::Global, across);
}

void Transform::SetGlobalX(float x, Point across)
{
    SetX(x, Type::Global, across);
}

void Transform::SetGlobalY(float y, Point across)
{
    SetY(y, Type::Global, across);
}

void Transform::SetBorderPosition(Vector2 const& p, Type type, Point your_point, Point parent_point)
{
    Vector2 tl, ds;
    switch (your_point)
    {
    case Transform::Point::LU:
        ds = pos - p;
        tl = p;
        break;
    case Transform::Point::CU:
        ds = p - pos;
        ds.y *= -1;
        ds.x = 0;
        tl = Vector2(pos.x, p.y);
        break;
    case Transform::Point::RU:
        ds = p - pos - Vector2(size.x, 0);
        ds.y *= -1;
        tl = Vector2(pos.x, p.y);
        break;
    case Transform::Point::LC:
        ds = p - pos;
        ds.y = 0;
        ds.x *= -1;
        tl = Vector2(p.x, pos.y);
        break;
    case Transform::Point::CC:
        break;
    case Transform::Point::RC:
        ds = p - pos - size;
        ds.y = 0;
        tl = pos;
        break;
    case Transform::Point::LD:
        ds = p - pos - Vector2(0, size.y);
        ds.x *= -1;
        tl = Vector2(p.x, pos.y);
        break;
    case Transform::Point::CD:
        ds = p - pos - size;
        ds.x = 0;
        tl = pos;
        break;
    case Transform::Point::RD:
        ds = p - pos - size;
        tl = pos;
        break;
    }

    Vector2 D;

    if (type == Type::Local) {
        if (GetGameObject()->HasParent()) {
            D = GetGameObject()->GetParent().lock()->transform->GetGlobalPosition(parent_point);
        }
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

void Transform::SetGlobalBorderPosition(Vector2 const& p, Point your_point, Point parent_point)
{
    SetBorderPosition(p, Type::Global, your_point, parent_point);
}

void Transform::SetLocalBorderPosition(Vector2 const& p, Point your_point, Point parent_point)
{
    SetBorderPosition(p, Type::Local, your_point, parent_point);
}

void Transform::SetSize(Vector2 const& NewSize, Point across)
{
    Vector2 d;
    switch (across)
    {
    case Transform::Point::LU:
        d = {0, 0};
        break;
    case Transform::Point::CU:
        d = {size.x/2 - NewSize.x/2, 0};
        break;
    case Transform::Point::RU:
        d = {size.x - NewSize.x, 0};
        break;
    case Transform::Point::LC:
        d = {0, size.y/2 - NewSize.y/2};
        break;
    case Transform::Point::CC:
        d = size/2 - NewSize/2;
        break;
    case Transform::Point::RC:
        d = {size.x - NewSize.x, size.y/2 - NewSize.y/2};
        break;
    case Transform::Point::LD:
        d = {0, size.y - NewSize.y};
        break;
    case Transform::Point::CD:
        d = {size.x/2 - NewSize.x/2, size.y - NewSize.y};
        break;
    case Transform::Point::RD:
        d = size - NewSize;
        break;
    }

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
        //EventController::Execute<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });

        //IEventOnEditable::CallOnEditable(gameObject.lock(), true, IEventOnEditable::State::Both);
        //IEventOnEditable::CallOnEditableChildren(gameObject.lock(), IEventOnEditable::State::Resize);
    }
}   

void Transform::SetWidth(float x, Point across)
{
    SetSize({ x, size.y }, across);
}

void Transform::SetHeight(float y, Point across)
{
    SetSize({ size.x, y }, across);
}

void Transform::SetAnchor(float x_min, float y_min, float x_max, float y_max)
{
    anchor.Minimum = {x_min, y_min};
    anchor.Maximum = {x_max, y_max};
}

void Transform::SetAnchorMin(float x, float y)
{
    anchor.Minimum = { x, y };
}

void Transform::SetAnchorMax(float x, float y)
{
    anchor.Maximum = {x, y};
}

void Transform::SetAnchorMinX(float x)
{
    anchor.Minimum.x = x;
}

void Transform::SetAnchorMinY(float y)
{
    anchor.Minimum.y = y;
}

void Transform::SetAnchorMaxX(float x)
{
    anchor.Maximum.x = x;
}

void Transform::SetAnchorMaxY(float y)
{
    anchor.Maximum.y = y;
}

void Transform::SetLeftByAnchor(float left)
{
    float old_x = pos.x;

    if (GetGameObject()->HasParent()) {
        auto parentTransform = GetGameObject()->GetParent().lock()->transform;
        float newLeft = parentTransform->pos.x + parentTransform->size.x * anchor.Minimum.x + left;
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

void Transform::SetTopByAnchor(float top)
{
    float old_y = pos.y;

    if (GetGameObject()->HasParent()) {
        auto parentTransform = GetGameObject()->GetParent().lock()->transform;
        float newTop = parentTransform->pos.y + parentTransform->size.y * anchor.Minimum.y + top;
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

void Transform::SetRightByAnchor(float right)
{
    float old_x = size.x;
    if (GetGameObject()->HasParent()) {
        auto parentTransform = GetGameObject()->GetParent().lock()->transform;
        float newRight = parentTransform->pos.x + parentTransform->size.x * anchor.Maximum.x + right;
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

void Transform::SetBottomByAnchor(float bottom)
{
    float old_y = size.y;

    if (GetGameObject()->HasParent()) {
        auto parentTransform = GetGameObject()->GetParent().lock()->transform;
        float newBottom = parentTransform->pos.y + parentTransform->size.y * anchor.Maximum.y + bottom;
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

void Transform::SetXByPivot(float x)
{
    float d{ 0 }, D{ 0 }, NewPos{ 0 }, delta{ 0 };

    d = size.x * pivot.x; // наш центер по пивоту

    if (GetGameObject()->HasParent()) {
        auto transform = GetGameObject()->GetParent().lock()->transform;
        D = transform->pos.x + transform->size.x * (anchor.Minimum.x + anchor.Maximum.x) / 2; // центер по якорям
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

void Transform::SetYByPivot(float y)
{
    float d{ 0 }, D{ 0 }, NewPos{ 0 }, delta{ 0 };

    d = size.y * pivot.y; // наш центер по пивоту

    if (GetGameObject()->HasParent()) {
        auto transform = GetGameObject()->GetParent().lock()->transform;
        D = transform->pos.y + transform->size.y * (anchor.Minimum.y + anchor.Maximum.y) / 2; // центер по якорям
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

void Transform::SetWidthByPivot(float width)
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

void Transform::SetHeightByPivot(float height)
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

float Transform::GetLeftByAnchor()
{
    if (GetGameObject()->HasParent()) {
        auto parentTransform = GetGameObject()->GetParent().lock()->transform;
        return pos.x - parentTransform->pos.x - parentTransform->size.x * anchor.Minimum.x;
    }

    return pos.x;
}

float Transform::GetTopByAnchor()
{
    if (GetGameObject()->HasParent()) {
        auto parentTransform = GetGameObject()->GetParent().lock()->transform;
        return pos.y - parentTransform->pos.y - parentTransform->size.y * anchor.Minimum.y;
    }

    return pos.y;
}

float Transform::GetRightByAnchor()
{
    if (GetGameObject()->HasParent()) {
        auto parentTransform = GetGameObject()->GetParent().lock()->transform;
        return pos.x + size.x - parentTransform->pos.x - parentTransform->size.x * anchor.Maximum.x;
    }

    return pos.x + size.x;
}

float Transform::GetBottomByAnchor()
{
    if (GetGameObject()->HasParent()) {
        auto parentTransform = GetGameObject()->GetParent().lock()->transform;
        return pos.y + size.y - parentTransform->pos.y - parentTransform->size.y * anchor.Maximum.y;
    }

    return pos.y + size.y;
}

float Transform::GetXByPivot()
{
    float D{ 0 };

    float d = size.x * pivot.x; // наш центер по пивоту

    if (GetGameObject()->HasParent()) {
        auto transform = GetGameObject()->GetParent().lock()->transform;
        D = transform->pos.x + transform->size.x * (anchor.Minimum.x + anchor.Maximum.x) / 2; // центер по якорям
    }

    return pos.x - D + d;
}

float Transform::GetYByPivot()
{
    float D{ 0 };

    float d = size.y * pivot.y; // наш центер по пивоту

    if (GetGameObject()->HasParent()) {
        auto transform = GetGameObject()->GetParent().lock()->transform;
        D = transform->pos.y + transform->size.y * (anchor.Minimum.y + anchor.Maximum.y) / 2; // центер по якорям
    }

    return pos.y - D + d;
}

void Transform::Move(Vector2 const& p)
{
    pos += p;
    if (!p.IsZero()) {
        ShiftPoses(p);
        EditData data;
        data.state = EditData::Move;
        //EventController::Execute<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
        EventController::ExecuteHierarchy<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });

        //IEventOnEditable::CallOnEditable(gameObject.lock(), true, IEventOnEditable::State::Move);
        //IEventOnEditable::CallOnEditableChildren(gameObject.lock(), IEventOnEditable::State::Move);
    }
}

void Transform::MoveX(float x)
{
    Move({ x,0 });
}

void Transform::MoveY(float y)
{
    Move({ 0,y });
}

Vector2 Transform::GetPosition(Type type, Point across, Point parent_point)
{
    Vector2 d, D, k, p;
    switch (across)
    {
    case Transform::Point::LU:
        break;
    case Transform::Point::CU:
        d = { size.x / 2, 0 };
        break;
    case Transform::Point::RU:
        d = { size.x, 0 };
        break;
    case Transform::Point::LC:
        d = { 0, size.y / 2 };
        break;
    case Transform::Point::CC:
        d = { size.x / 2, size.y / 2 };
        break;
    case Transform::Point::RC:
        d = { size.x, size.y / 2 };
        break;
    case Transform::Point::LD:
        d = { 0, size.y };
        break;
    case Transform::Point::CD:
        d = { size.x / 2, size.y };
        break;
    case Transform::Point::RD:
        d = size;
        break;
    }

    if (type == Type::Local && GetGameObject()->HasParent()) {
        D = GetGameObject()->GetParent().lock()->transform->GetGlobalPosition(parent_point);
    }

    k = pos - D;
    p = k + d;

    return p;
}

float Transform::GetX(Type type, Point across, Point parent_point)
{
    float NewPos{ 0 };
    switch (across)
    {
    case Transform::Point::LU:
    case Transform::Point::LC:
    case Transform::Point::LD:
        NewPos = pos.x;
        break;
    case Transform::Point::CU:
    case Transform::Point::CC:
    case Transform::Point::CD:
        NewPos = pos.x + size.x / 2;
        break;
    case Transform::Point::RU:
    case Transform::Point::RC:
    case Transform::Point::RD:
        NewPos = pos.x + size.x;
        break;
    }
    if (type == Type::Local && GetGameObject()->HasParent()) NewPos -= GetGameObject()->GetParent().lock()->transform->GetGlobalX(parent_point);
    return NewPos;
}

float Transform::GetY(Type type, Point across, Point parent_point)
{
    float NewPos{ 0 };
    switch (across)
    {
    case Transform::Point::LU:
    case Transform::Point::CU:
    case Transform::Point::RU:
        NewPos = pos.y;
        break;
    case Transform::Point::LC:
    case Transform::Point::CC:
    case Transform::Point::RC:
        NewPos = pos.y + size.y / 2;
        break;
    case Transform::Point::LD:
    case Transform::Point::CD:
    case Transform::Point::RD:
        NewPos = pos.y + size.y;
        break;
    }
    if (type == Type::Local && GetGameObject()->HasParent()) NewPos -= GetGameObject()->GetParent().lock()->transform->GetGlobalY(parent_point);
    return NewPos;
}

Vector2 Transform::GetLocalPosition(Point across, Point parent_point)
{
    return GetPosition(Type::Local, across, parent_point);
}

float Transform::GetLocalX(Point across, Point parent_point)
{
    return GetX(Type::Local, across, parent_point);
}

float Transform::GetLocalY(Point across, Point parent_point)
{
    return GetY(Type::Local, across, parent_point);
}

Vector2 Transform::GetGlobalPosition(Point across)
{
    return GetPosition(Type::Global, across);
}

float Transform::GetGlobalX(Point across)
{
    return GetX(Type::Global, across);
}

float Transform::GetGlobalY(Point across)
{
    return GetY(Type::Global, across);
}


Vector2 Transform::GetSize()
{
    return size;
}

float Transform::GetWidth()
{
    return size.x;
}

float Transform::GetHeight()
{
    return size.y;
}

Vector2 Transform::GetAnchorMin() const
{
    return anchor.Minimum;
}

Vector2 Transform::GetAnchorMax() const
{
    return anchor.Maximum;
}

float Transform::GetAnchorMinX() const
{
    return anchor.Minimum.x;
}

float Transform::GetAnchorMinY() const
{
    return anchor.Minimum.y;
}

float Transform::GetAnchorMaxX() const
{
    return anchor.Maximum.x;
}

float Transform::GetAnchorMaxY() const
{
    return anchor.Maximum.y;
}

bool Transform::Contains(Vector2 const& p)
{
    return p.x >= pos.x && p.y >= pos.y && p.x <= pos.x + size.x && p.y <= pos.y + size.y;
}

bool Transform::PopTransformUpdate()
{   
    if (!isTransformUpdated) return false;
    isTransformUpdated = false;
    return true;
}

void Transform::ShiftPoses(Vector2 d)
{
    for (auto i : GetGameObject()->GetChildren()) {
        ShiftPoses(i->transform, d);
    }
    isTransformUpdated = true;
}

void Transform::ShiftPoses(std::shared_ptr<Transform> t, Vector2 d)
{
    if (d.IsZero()) return;
    t->pos += d;
    for (auto i : t->GetGameObject()->GetChildren()) {
        ShiftPoses(i->transform, d);
    }
}

void Transform::Shift(Rect r)
{
    for (auto i : GetGameObject()->GetChildren()) {
        Shift(i->transform, r);
    }
    isTransformUpdated = true;
}

void Transform::Shift(std::shared_ptr<Transform> t, Rect r)
{
    if (r.IsZero()) return;

    Vector2 size { r.Minus().MultiplyTermWise(t->anchor.Minus()) };
    
    r.left  *= 1 - t->anchor.Minimum.x;
    r.top   *= 1 - t->anchor.Minimum.y;
    r.right *= t->anchor.Minimum.x;
    r.bottom *= t->anchor.Minimum.y;
    Vector2 delta = {r.left+r.right, r.top+r.bottom};

    t->size += size; 
    t->pos += delta;

    for (auto i : t->GetGameObject()->GetChildren()) {
        Shift(i->transform, { delta, delta + size });
    }
}

