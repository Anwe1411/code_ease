#include <string>
#include "json.hpp"

using json = nlohmann::json;

class AIService {
public:
    static std::string analyzeMistake(const std::string& code, const std::string& problemTitle);
    static std::string getFullSolution(const std::string& problemTitle);
    static json validateCode(const std::string& code, const std::string& problemTitle);
};

