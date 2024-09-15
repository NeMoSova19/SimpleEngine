#pragma once
#include <Engine/System/Component.hpp>
#include <Engine/Events/IEventOnEditable.hpp>
#include <Engine/Components/2D/Transform.hpp>

struct LayoutGroup  : public virtual BasicClass {
	void SetAlignment(Transform::Point);
	void SetTotalAlignment(Transform::Point);
	void SetControlChildrens(bool c);

	void SetAdaptive(bool width, bool height);
	void SetAdaptiveWidth(bool width); 
	void SetAdaptiveHeight(bool height);

	void SetCellSize(Vector2 cs);
	void SetCellWidth(float cs);
	void SetCellHeight(float cs);

protected:
	virtual void upd() = 0;

	Transform::Point alignment{ Transform::Point::CC };
	Transform::Point total_alignment{ Transform::Point::CC };
	bool control_childrens{ false };
	bool adaptive_width{ false };
	bool adaptive_height{ false };
	Vector2 cell_size{ 50, 50 }; // x - width, y - height

public:
    BasicClass* New() override; 
    BasicClass* Copy() override;

    std::string GetName() override;
    size_t GetHash() override;
    void Reset(std::string_view const& name = "") override;

    std::vector<std::pair<const std::string, SVariable>> GetFields() override;
    SVariable GetField(std::string_view const& name) override;
    std::vector<std::string> const& GetFieldNames() override;
    bool HasFieldName(std::string_view const& name) override;

    Json Serialize() override;
    void Deserialize(Json const& json) override;

private:
	static inline
	struct _{
		_();
		~_();
	} __init_class__;
};


struct HorizontalLayoutGroup :  public virtual BasicClass, public LayoutGroup, public Component, public IEventOnEditable {
	void OnEditable(IEventOnEditable::State) override;
	void OnEditableChildren(IEventOnEditable::State) override;

	enum CellSettings : uint8_t
	{
		FCFS = 2,  // фикс кол-во, фиксированный размер
		FCAS = 0,  // фикс кол-во, адаптивный размер
		ACFS = 1,  // адап кол-во, фиксированный размер
		ACAS = 3   // адап кол-во, адаптивный размер
	};

	void SetPersent(size_t i, float percent);

	void SetSettings(CellSettings sett);

	void SetShift(float shift);

	void SetCount(size_t cc);

private:
	void upd() override;

	std::vector<float> percents{ 1.f };

	CellSettings settings{ CellSettings::ACFS };

	float cell_shift{ 0 };
	size_t cell_count{ 1 };

public:
    BasicClass* New() override; 
    BasicClass* Copy() override;

    std::string GetName() override;
    size_t GetHash() override;
    void Reset(std::string_view const& name = "") override;

    std::vector<std::pair<const std::string, SVariable>> GetFields() override;
    SVariable GetField(std::string_view const& name) override;
    std::vector<std::string> const& GetFieldNames() override;
    bool HasFieldName(std::string_view const& name) override;

    Json Serialize() override;
    void Deserialize(Json const& json) override;

private:
	static inline
	struct _{
		_();
		~_();
	} __init_class__;
};


struct VerticalLayoutGroup :  public virtual BasicClass, public LayoutGroup, public Component, public IEventOnEditable {
	void OnEditable(IEventOnEditable::State) override;
	void OnEditableChildren(IEventOnEditable::State) override;

	enum CellSettings : uint8_t
	{
		FCFS = 2,  // фикс кол-во, фиксированный размер
		FCAS = 0,  // фикс кол-во, адаптивный размер
		ACFS = 1,  // адап кол-во, фиксированный размер
		ACAS=3   // адап кол-во, адаптивный размер
	};

	void SetPersent(size_t i, float percent);

	void SetSettings(CellSettings sett);

	void SetShift(float shift);

	void SetCount(size_t cc);

private:
	void upd() override;

	std::vector<float> percents{ 1.f };

	CellSettings settings{ CellSettings::ACFS };

	float cell_shift{ 0 }; 
	size_t cell_count{ 1 }; 

public:
    BasicClass* New() override; 
    BasicClass* Copy() override;

    std::string GetName() override;
    size_t GetHash() override;
    void Reset(std::string_view const& name = "") override;

    std::vector<std::pair<const std::string, SVariable>> GetFields() override;
    SVariable GetField(std::string_view const& name) override;
    std::vector<std::string> const& GetFieldNames() override;
    bool HasFieldName(std::string_view const& name) override;

    Json Serialize() override;
    void Deserialize(Json const& json) override;

private:
	static inline
	struct _{
		_();
		~_();
	} __init_class__;
};


struct ColumnGridLayoutGroup :  public virtual BasicClass, public LayoutGroup, public Component, public IEventOnEditable {
	void OnEditable(IEventOnEditable::State) override;
	void OnEditableChildren(IEventOnEditable::State) override;

	enum CellSettings : uint8_t
	{
		FCFS=2,  // фикс кол-во, фиксированный размер
		FCAS=0,  // фикс кол-во, адаптивный размер
		ACFS=1,  // адап кол-во, фиксированный размер
		//ACAS=3   // адап кол-во, адаптивный размер   // !-убрать-!
	};

	void SetPersentRow(size_t i, float percent);
	void SetPersentColumn(size_t i, float percent);

	void SetCellSettings(CellSettings rows, CellSettings columns);
	void SetRowSettings(CellSettings rows);
	void SetColumnSettings(CellSettings columns);

	void SetCellShift(Vector2 cs);
	void SetWidthShift(float cs);
	void SetHeightShift(float cs);

	void SetCellCount(Vector2T<size_t> cc);
	void SetRowCount(size_t cc);
	void SetColumnCount(size_t cc);

private:
	void upd() override;

	std::vector<float> percents_row{ 1.f }; // row_size_final = row_size * percent[i]
	std::vector<float> percents_column{ 1.f };	

	CellSettings rowSettings{CellSettings::ACFS};
	CellSettings columnSettings{CellSettings::FCFS};

	Vector2 cell_shift{ 0, 0 }; // x - width, y - height
	Vector2T<size_t> cell_count{ 1, 1 }; // x - columns y - rows

	/*
	
	TODO:
	
		1) скрывать лишнее

	*/

public:
    BasicClass* New() override; 
    BasicClass* Copy() override;

    std::string GetName() override;
    size_t GetHash() override;
    void Reset(std::string_view const& name = "") override;

    std::vector<std::pair<const std::string, SVariable>> GetFields() override;
    SVariable GetField(std::string_view const& name) override;
    std::vector<std::string> const& GetFieldNames() override;
    bool HasFieldName(std::string_view const& name) override;

    Json Serialize() override;
    void Deserialize(Json const& json) override;

private:
	static inline
	struct _{
		_();
		~_();
	} __init_class__;
};