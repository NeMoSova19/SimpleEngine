#include <Engine/Components/2D/Image.hpp>
#include <Engine/Core/ITransform.hpp>


void Sprite::OnEditable(EditData state)
{
	/*var[0].position = GetGameObject()->transform->GetPosition(ITransform::Type::Global, ITransform::Point::LU);
	var[1].position = GetGameObject()->transform->GetPosition(ITransform::Type::Global, ITransform::Point::RU);
	var[2].position = GetGameObject()->transform->GetPosition(ITransform::Type::Global, ITransform::Point::RD);
	var[3].position = GetGameObject()->transform->GetPosition(ITransform::Type::Global, ITransform::Point::LD);*/
}

void Sprite::OnDrawAdvanced(std::shared_ptr<VertexAdvanced>&, RenderStates&)
{
	//if (anim_time != 0) {
	//	total_anim_time += Time::GetDeltaTime();
	//	if (total_anim_time >= anim_time) {
	//		total_anim_time -= anim_time;
	//		NextNumber();
	//	}
	//}
	//Windower::Draw(var, rs);
}

void Sprite::SetColor(RGBA color)
{
	////GameObject::NeedDraw = true;
	//if (RGBA::RGBA_equals(this->col, color)) return;
	//this->col = color;
	//var[0].color = col;
	//var[1].color = col;
	//var[2].color = col;
	//var[3].color = col;
}

void Sprite::SetImage(std::string path)
{
	//if (path == this->image_path) return;
	//this->image_path = path;

	//if (path.empty()) {
	//	this->rs.texture = nullptr;
	//	return;
	//}

	////this->rs.texture = &ResourceManager::GetTexture(path);
	//upd();
}

void Sprite::SetRowCount(size_t cnt)
{
	row_count = cnt;
	upd();
}

void Sprite::SetColumnCount(size_t cnt)
{
	column_count = cnt;
	upd();
}

void Sprite::SetNumber(size_t num)
{
	number = num;
	upd();
}

void Sprite::SetRow(size_t cnt)
{
	size_t column = GetColumn();
	number = cnt * column_count + column;
	upd();
}

void Sprite::SetColumn(size_t cnt)
{
	size_t row = GetRow();
	number = row * column_count + cnt;
	upd();
}

void Sprite::NextNumber()
{
	number++;
	number %= row_count * column_count;
	upd();
}

void Sprite::SetAnimationTime(float sec)
{
	anim_time = sec;
	total_anim_time = 0;
}

RGBA Sprite::GetColor()
{
	return col;
}

std::string Sprite::GetImage()
{
	return image_path;
}

size_t Sprite::GetRowCount()
{
	return row_count;
}

size_t Sprite::GetColumnCount()
{
	return column_count;
}

size_t Sprite::GetNumber()
{
	return number;
}

size_t Sprite::GetRow()
{
	return number / column_count;
}

size_t Sprite::GetColumn()
{
	return number % column_count;
}


float Sprite::GetAnimationTime()
{
	return anim_time;
}

void Sprite::upd()
{
	////GameObject::NeedDraw = true;
	//auto [width, height] = this->rs.texture->getSize();
	//float w, h;
	//w = (float)width / column_count;
	//h = (float)height / row_count;
	//size_t r, c;
	//r = GetRow();
	//c = GetColumn();
	//
	//this->var[0].texCoords = { c*w, r*h };
	//this->var[1].texCoords = { c*w+w, r*h };
	//this->var[2].texCoords = { c*w+w, r*h+h };
	//this->var[3].texCoords = { c*w, r*h+h };
}

CLASSREGISTER1CPP(Sprite)
PATHFORCOMPONENT("2D/")
ADDBASES(GraphicComponent)
DEFINEVAR(col)
DEFINEVAR(image_path)
DEFINEVAR(anim_time)
DEFINEVAR(total_anim_time)
DEFINEVAR(column_count)
DEFINEVAR(row_count)
DEFINEVAR(number)
CLASSREGISTER2CPP