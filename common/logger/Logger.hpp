#include <string>

class Logger
{
private:

public:
    Logger();
    ~Logger();
    void Log(const std::string& message);
};


Logger::Logger()
{
}

Logger::~Logger()
{
}
