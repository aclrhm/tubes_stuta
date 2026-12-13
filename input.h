#ifndef INPUT_H
#define INPUT_H
#include <string>

std::string bacaTeks(const std::string &pesan, size_t maks);
int bacaInt(const std::string &pesan, int min, int maks);
float bacaFloat(const std::string &pesan, float min, float maks);
#endif
