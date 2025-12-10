#include "Logger.h"

Logger::Logger() = default;

Logger::~Logger() {
    close();
}

void Logger::setDirectory(const std::string& directory) {
    // 디렉토리 경로 끝이 '/'로 끝나도록 보정
    if (!directory.empty() && directory.back() != '/' && directory.back() != '\\') {
        this->directory_ = directory + "/";
    } else {
        this->directory_ = directory;
    }
}

bool Logger::createLogFile(const std::string& fileKey, const std::vector<std::string>& nameParts) {
    if (fileBasenames_.count(fileKey)) {
        std::cerr << "Error: Log file key '" << fileKey << "' already exists." << std::endl;
        return false;
    }

    std::stringstream ss;
    for (size_t i = 0; i < nameParts.size(); ++i) {
        ss << nameParts[i] << (i == nameParts.size() - 1 ? "" : "_");
    }
    fileBasenames_[fileKey] = ss.str();
    return true;
}

void Logger::enableTimestamp(bool enable) {
    this->useTimestamp_ = enable;
}

bool Logger::buildAndOpen() {
    if (built_) {
        std::cerr << "Warning: Logger has already been built." << std::endl;
        return true;
    }

    try {
        if (!std::filesystem::exists(this->directory_)) {
            std::filesystem::create_directories(this->directory_);
        }
    } catch (const std::filesystem::filesystem_error& e) {
        std::cerr << "Failed to create directory: " << e.what() << std::endl;
        return false;
    }

    std::string timestamp_str;
    if (useTimestamp_) {
        timestamp_str = getCurrentTimestamp();
    }

    for (const auto& pair : fileBasenames_) {
        const std::string& key = pair.first;
        const std::string& basename = pair.second;
        
        std::string fullPath = directory_ + basename + timestamp_str + ".txt";
        
        fileStreams_[key].open(fullPath);
        if (!fileStreams_[key].is_open()) {
            std::cerr << "Error opening file: " << fullPath << std::endl;
            close(); // 하나라도 실패하면 모든 파일을 닫고 실패 반환
            return false;
        }
    }

    built_ = true;
    return true;
}

void Logger::log(const std::string& fileKey, const std::string& data) {
    std::lock_guard<std::mutex> lock(mtx_);
    auto it = fileStreams_.find(fileKey);
    if (it != fileStreams_.end()) {
        if (it->second.is_open()) {
            it->second << data << '\n'; // 성능을 위해 std::endl 대신 '\n' 사용
        }
    } else {
        // 이 경고는 매우 자주 발생할 수 있으므로, 필요시에만 활성화
        // std::cerr << "Warning: Log key '" << fileKey << "' not found." << std::endl;
    }
}

void Logger::flush(const std::string& fileKey) {
    std::lock_guard<std::mutex> lock(mtx_);
    auto it = fileStreams_.find(fileKey);
    if (it != fileStreams_.end() && it->second.is_open()) {
        it->second.flush(); // 버퍼의 내용을 디스크에 즉시 쓰기
    }
}
void Logger::close() {
    std::lock_guard<std::mutex> lock(mtx_);
    for (auto& pair : fileStreams_) {
        if (pair.second.is_open()) {
            pair.second.close();
        }
    }
    fileStreams_.clear();
    built_ = false;
}

std::string Logger::getCurrentTimestamp() const {
    auto now = std::chrono::system_clock::now();
    auto timeT = std::chrono::system_clock::to_time_t(now);
    std::tm localTime;

#ifdef _WIN32
    localtime_s(&localTime, &timeT);
#else
    localtime_r(&timeT, &localTime);
#endif

    std::ostringstream oss;
    oss << "_" << std::put_time(&localTime, "%Y%m%d_%H%M%S");
    return oss.str();
}