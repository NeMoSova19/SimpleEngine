#pragma once

//template<class T>
//struct AVG 
//{	
//    AVG() = default;
//    AVG(size_t history_size) : history_size(history_size) {}
//
//	void Push(T const& val) {
//		history.emplace_back(val);
//		sum += val;
//		if (history.size() > history_size) {
//			sum -= history.front();
//			history.pop_front();
//		}
//	}
//
//    AVG& operator = (T const& val) {
//        history.emplace_back(val);
//        sum += val;
//        if (history.size() > history_size) {
//            sum -= history.front();
//            history.pop_front();
//        }
//        return *this;
//    }
//
//	template<class D = double>
//	D GetAVG() {
//		if (history.empty()) return double(T());
//		return D(sum) / D(history_size);
//	}
//
//private:
//    size_t history_size{ 100 };
//	T sum{ T()};
//	std::list<T> history;
//
//};
//
//template<class T>
//struct OrderedListWithMax {
//	OrderedListWithMax(size_t size, T placeHolder) : m_power((size_t)ceil(log2(size))), m_size((size_t)pow(2, m_power))
//	{
//		m_data.assign(size_t(pow(2, m_power + 1) - 1), placeHolder);
//	}
//
//	T& operator [] (size_t index) {
//		return m_data[m_data.size() - m_size + index];
//	}
//
//	size_t size() {
//		return m_size;
//	}
//
//	void insert(T const& val) {
//		size_t real_pos = m_data.size() - m_size + m_insert_pos;
//		m_data[real_pos] = val;
//		m_insert_pos++;
//		if (m_insert_pos >= m_size) m_insert_pos = 0;
//
//		Update((real_pos - 1) / 2);
//	}
//
//	void insert(T&& val) {
//		size_t real_pos = m_data.size() - m_size + m_insert_pos;
//		m_data[real_pos] = std::move(val);
//		m_insert_pos++;
//		if (m_insert_pos >= m_size) m_insert_pos = 0;
//
//		Update((real_pos - 1) / 2);
//	}
//
//	T get_max() {
//		return m_data[0];
//	}
//
//	//std::vector<T>::iterator begin() {
//	//	return m_data.begin() + (m_data.size() - m_size);
//	//}
//	//
//	//std::vector<T>::iterator end() {
//	//	return m_data.end();
//	//}
//
//private:
//	void Update(size_t i) {
//		size_t left, right;
//		left = i * 2 + 1;
//		right = i * 2 + 2;
//
//		m_data[i] = std::max(m_data[left], m_data[right]);
//
//		if (i != 0) Update((i - 1) / 2);
//	}
//
//private:
//	std::vector<T> m_data;
//	size_t m_power;
//	size_t m_size;
//	size_t m_insert_pos{ 0 };
//};