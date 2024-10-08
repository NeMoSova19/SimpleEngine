#include <Engine/Events/EventController.hpp>

std::map<std::string, std::map<size_t, std::function<void(std::shared_ptr<IBaseEventData>)>>>	EventController::sub{};
std::map<size_t, std::map<size_t, std::function<void(std::shared_ptr<IBaseEventData>)>>>		EventController::sub2{};