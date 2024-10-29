#pragma once
// #include <INI/INIReader.h>

// INIReader reader("test.ini");
// if (reader.ParseError() < 0) {
// 	std::cout << "Can't load 'test.ini'\n";
// 	return 1;
// }
// std::cout << "Config loaded from 'test.ini':\n";
// std::cout << "  version = " << reader.GetInteger("protocol", "version", -1) << "\n";
// std::cout << "  name = " << reader.Get("user", "name", "UNKNOWN") << "\n";
// std::cout << "  email = " << reader.Get("user", "email", "UNKNOWN") << "\n";
// std::cout << "  active = " << std::boolalpha << reader.GetBoolean("user", "active", true) << "\n";
// std::cout << "  pi = " << reader.GetReal("user", "pi", -1) << "\n";
// std::cout << "  trillion = " << reader.GetInteger64("user", "trillion", -1) << "\n";