#pragma once
#include <limits>
#include <stdint.h>
#include <string>
#include <stack>

struct Function;
struct Type;

// labels
namespace ImGui {
	// float
	extern bool LabelTextEx(const char* label, const char* str_id, float* value, float step = 0.1f, float min = -std::numeric_limits<float>::max(), float max = std::numeric_limits<float>::max());

	// double
	extern bool LabelTextEx(const char* label, const char* str_id, double* value, double step = 0.1f, double min = -std::numeric_limits<double>::max(), double max = std::numeric_limits<double>::max());

	// int8_t
	extern bool LabelTextEx(const char* label, const char* str_id, int8_t* value, int8_t step = 1, int8_t min = std::numeric_limits<int8_t>::min(), int8_t max = std::numeric_limits<int8_t>::max());

	// int16_t
	extern bool LabelTextEx(const char* label, const char* str_id, int16_t* value, int16_t step = 1, int16_t min = std::numeric_limits<int16_t>::min(), int16_t max = std::numeric_limits<int16_t>::max());

	// int32_t
	extern bool LabelTextEx(const char* label, const char* str_id, int32_t* value, int32_t step = 1, int32_t min = std::numeric_limits<int32_t>::min(), int32_t max = std::numeric_limits<int32_t>::max());

	// int64_t
	extern bool LabelTextEx(const char* label, const char* str_id, int64_t* value, int64_t step = 1, int64_t min = std::numeric_limits<int64_t>::min(), int64_t max = std::numeric_limits<int64_t>::max());

	// uint8_t
	extern bool LabelTextEx(const char* label, const char* str_id, uint8_t* value, uint8_t step = 1, uint8_t min = std::numeric_limits<uint8_t>::min(), uint8_t max = std::numeric_limits<uint8_t>::max());

	// uint16_t
	extern bool LabelTextEx(const char* label, const char* str_id, uint16_t* value, uint16_t step = 1, uint16_t min = std::numeric_limits<uint16_t>::min(), uint16_t max = std::numeric_limits<uint16_t>::max());

	// uint32_t
	extern bool LabelTextEx(const char* label, const char* str_id, uint32_t* value, uint32_t step = 1, uint32_t min = std::numeric_limits<uint32_t>::min(), uint32_t max = std::numeric_limits<uint32_t>::max());

	// uint64_t
	extern bool LabelTextEx(const char* label, const char* str_id, uint64_t* value, uint64_t step = 1, uint64_t min = std::numeric_limits<uint64_t>::min(), uint64_t max = std::numeric_limits<uint64_t>::max());
}






// fields
namespace ImGui{
	// float
	extern bool InputFieldEx(const char* str_id, float* value, float min = -std::numeric_limits<float>::max(), float max = std::numeric_limits<float>::max());

	// double
	extern bool InputFieldEx(const char* str_id, double* value, double min = -std::numeric_limits<double>::max(), double max = std::numeric_limits<double>::max());

	// int8_t
	extern bool InputFieldEx(const char* str_id, int8_t* value, int8_t min = std::numeric_limits<int8_t>::min(), int8_t max = std::numeric_limits<int8_t>::max());

	// int16_t
	extern bool InputFieldEx(const char* str_id, int16_t* value, int16_t min = std::numeric_limits<int16_t>::min(), int16_t max = std::numeric_limits<int16_t>::max());

	// int32_t
	extern bool InputFieldEx(const char* str_id, int32_t* value, int32_t min = std::numeric_limits<int32_t>::min(), int32_t max = std::numeric_limits<int32_t>::max());

	// int64_t
	extern bool InputFieldEx(const char* str_id, int64_t* value, int64_t min = std::numeric_limits<int64_t>::min(), int64_t max = std::numeric_limits<int64_t>::max());

	// uint8_t
	extern bool InputFieldEx(const char* str_id, uint8_t* value, uint8_t min = std::numeric_limits<uint8_t>::min(), uint8_t max = std::numeric_limits<uint8_t>::max());

	// uint16_t
	extern bool InputFieldEx(const char* str_id, uint16_t* value, uint16_t min = std::numeric_limits<uint16_t>::min(), uint16_t max = std::numeric_limits<uint16_t>::max());

	// uint32_t
	extern bool InputFieldEx(const char* str_id, uint32_t* value, uint32_t min = std::numeric_limits<uint32_t>::min(), uint32_t max = std::numeric_limits<uint32_t>::max());

	// uint64_t
	extern bool InputFieldEx(const char* str_id, uint64_t* value, uint64_t min = std::numeric_limits<uint64_t>::min(), uint64_t max = std::numeric_limits<uint64_t>::max());
}





// with Type





// labels
namespace ImGui {
	// float
	extern bool LabelTextEx(const char* label, const char* str_id, Type& val, size_t id, float step = 0.1f, float min = -std::numeric_limits<float>::max(), float max = std::numeric_limits<float>::max());

	// double
	extern bool LabelTextEx(const char* label, const char* str_id, Type& val, size_t id, double step = 0.1f, double min = -std::numeric_limits<double>::max(), double max = std::numeric_limits<double>::max());

	// int8_t
	extern bool LabelTextEx(const char* label, const char* str_id, Type& val, size_t id, int8_t step = 1, int8_t min = std::numeric_limits<int8_t>::min(), int8_t max = std::numeric_limits<int8_t>::max());

	// int16_t
	extern bool LabelTextEx(const char* label, const char* str_id, Type& val, size_t id, int16_t step = 1, int16_t min = std::numeric_limits<int16_t>::min(), int16_t max = std::numeric_limits<int16_t>::max());

	// int32_t
	extern bool LabelTextEx(const char* label, const char* str_id, Type& val, size_t id, int32_t step = 1, int32_t min = std::numeric_limits<int32_t>::min(), int32_t max = std::numeric_limits<int32_t>::max());

	// int64_t
	extern bool LabelTextEx(const char* label, const char* str_id, Type& val, size_t id, int64_t step = 1, int64_t min = std::numeric_limits<int64_t>::min(), int64_t max = std::numeric_limits<int64_t>::max());

	// uint8_t
	extern bool LabelTextEx(const char* label, const char* str_id, Type& val, size_t id, uint8_t step = 1, uint8_t min = std::numeric_limits<uint8_t>::min(), uint8_t max = std::numeric_limits<uint8_t>::max());

	// uint16_t
	extern bool LabelTextEx(const char* label, const char* str_id, Type& val, size_t id, uint16_t step = 1, uint16_t min = std::numeric_limits<uint16_t>::min(), uint16_t max = std::numeric_limits<uint16_t>::max());

	// uint32_t
	extern bool LabelTextEx(const char* label, const char* str_id, Type& val, size_t id, uint32_t step = 1, uint32_t min = std::numeric_limits<uint32_t>::min(), uint32_t max = std::numeric_limits<uint32_t>::max());

	// uint64_t
	extern bool LabelTextEx(const char* label, const char* str_id, Type& val, size_t id, uint64_t step = 1, uint64_t min = std::numeric_limits<uint64_t>::min(), uint64_t max = std::numeric_limits<uint64_t>::max());
}





// fields
namespace ImGui {
	// float
	extern bool InputFieldExF(const char* str_id, Type& val, size_t id, float min = -std::numeric_limits<float>::max(), float max = std::numeric_limits<float>::max());

	// double
	extern bool InputFieldExD(const char* str_id, Type& val, size_t id, double min = -std::numeric_limits<double>::max(), double max = std::numeric_limits<double>::max());

	// int8_t
	extern bool InputFieldExi8(const char* str_id, Type& val, size_t id, int8_t min = std::numeric_limits<int8_t>::min(), int8_t max = std::numeric_limits<int8_t>::max());

	// int16_t
	extern bool InputFieldExi16(const char* str_id, Type& val, size_t id, int16_t min = std::numeric_limits<int16_t>::min(), int16_t max = std::numeric_limits<int16_t>::max());

	// int32_t
	extern bool InputFieldExi32(const char* str_id, Type& val, size_t id, int32_t min = std::numeric_limits<int32_t>::min(), int32_t max = std::numeric_limits<int32_t>::max());

	// int64_t
	extern bool InputFieldExi64(const char* str_id, Type& val, size_t id, int64_t min = std::numeric_limits<int64_t>::min(), int64_t max = std::numeric_limits<int64_t>::max());

	// uint8_t
	extern bool InputFieldExu8(const char* str_id, Type& val, size_t id, uint8_t min = std::numeric_limits<uint8_t>::min(), uint8_t max = std::numeric_limits<uint8_t>::max());

	// uint16_t
	extern bool InputFieldExu16(const char* str_id, Type& val, size_t id, uint16_t min = std::numeric_limits<uint16_t>::min(), uint16_t max = std::numeric_limits<uint16_t>::max());

	// uint32_t
	extern bool InputFieldExu32(const char* str_id, Type& val, size_t id, uint32_t min = std::numeric_limits<uint32_t>::min(), uint32_t max = std::numeric_limits<uint32_t>::max());

	// uint64_t
	extern bool InputFieldExu64(const char* str_id, Type& val, size_t id, uint64_t min = std::numeric_limits<uint64_t>::min(), uint64_t max = std::numeric_limits<uint64_t>::max());
}


namespace ImGuiHistory {

	extern std::stack<std::string> path;

	void BeforeEdit(Type& var);
	void AfterEdit(Type& var);
}


namespace ImGui {

    void DrawNull(const std::string& name);

    void DrawIntegral(const std::string& name, Type& var, size_t id);

    void DrawFloat(const std::string& name, Type& var, size_t id);

    void DrawBool(const std::string& name, Type& var, size_t id);

    void DrawPair(const std::string& name, Type& var, size_t id);

    void DrawRawPointer(const std::string& name, Type& var, size_t id);

    void DrawSmartPointer(const std::string& name, Type& var, size_t id);

    void DrawEnum(const std::string& name, Type& var, size_t id);

    void DrawChar(const std::string& name, Type& var, size_t id);

	void DrawString(const std::string& name, Type& var, size_t id);

	void DrawIterableSimple(const std::string& name, Type& var, size_t id);

	void DrawIterablePair(const std::string& name, Type& var, size_t id);
	
	void DrawObject(const std::string& name, Type& var, size_t id);

	void DrawFunctions(const std::string& name, Function f);

	void DrawTypeVariable(const std::string& name, Type& var, size_t id);

}