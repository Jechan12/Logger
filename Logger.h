#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <filesystem>
#include <iostream>
#include <sstream>
#include <chrono>
#include <iomanip>
#include <mutex>

class Logger {
public:
    Logger();
    ~Logger();

    // 복사 및 대입을 막아 단일 인스턴스의 소유권을 명확히 함
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    /**
     * @brief 로그 파일들이 저장될 기본 디렉토리를 설정합니다.
     * @param directory 로그 파일을 저장할 경로
     */
    void setDirectory(const std::string& directory);

    /**
     * @brief 새로운 로그 파일을 생성하도록 등록합니다.
     * 파일 이름은 nameParts 벡터의 요소들을 '_'로 연결하여 만들어집니다.
     * @param fileKey 이 로그 파일을 식별할 고유한 키 (예: "states", "torques")
     * @param nameParts 파일 이름을 구성할 문자열 조각들의 벡터
     * @return 성공 시 true, fileKey가 중복될 경우 false
     */
    bool createLogFile(const std::string& fileKey, const std::vector<std::string>& nameParts);

    /**
     * @brief 모든 파일 이름에 타임스탬프를 추가할지 여부를 설정합니다.
     * @param enable true이면 타임스탬프를 사용합니다.
     */
    void enableTimestamp(bool enable);

    /**
     * @brief 등록된 모든 로그 파일들을 생성하고 엽니다. 로깅 시작 전에 반드시 호출해야 합니다.
     * @return 모든 파일을 여는 데 성공하면 true
     */
    bool buildAndOpen();

    /**
     * @brief 지정된 로그 파일에 데이터를 한 줄 씁니다. (스레드 안전)
     * @param fileKey 데이터를 쓸 파일의 고유 키
     * @param data 기록할 문자열 데이터
     */
    void log(const std::string& fileKey, const std::string& data);

    /**
     * @brief 지정된 로그 파일의 버퍼를 강제로 디스크에 씁니다.
     * @param fileKey 플러시할 파일의 고유 키
     */
    void flush(const std::string& fileKey);


    /**
     * @brief 열려있는 모든 로그 파일을 닫습니다.
     */
    void close();

private:
    std::string directory_ = "../data/";
    bool useTimestamp_ = false;
    bool built_ = false;

    // 파일 키와 파일 이름(경로 제외)을 매핑
    std::map<std::string, std::string> fileBasenames_; 
    // 파일 키와 실제 파일 스트림을 매핑
    std::map<std::string, std::ofstream> fileStreams_;

    std::mutex mtx_;

    std::string getCurrentTimestamp() const;
};

#endif // LOGGER_H