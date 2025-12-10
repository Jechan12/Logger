# Simple C++ Logger

A lightweight, thread-safe, and flexible C++ logging utility designed for managing multiple log files simultaneously. It supports automatic directory creation, timestamping, and clean file management.

## Features

- **Multi-File Management**: Log to multiple files simultaneously using unique string keys.
- **Thread-Safe**: Built-in mutex protection ensures safe logging from multiple threads.
- **Automatic Directory Creation**: Automatically creates the target directory if it doesn't exist.
- **Timestamping**: Optional automatic timestamp suffixing (e.g., `_20231024_153000`) to prevent file overwrites.
- **Cross-Platform**: Compatible with Linux and Windows (uses C++17 `<filesystem>`).
- **Performance**: Optimized to use `\n` for writing lines and provides manual control over flushing.

## Requirements

- C++17 or later (requires `<filesystem>`)
- Standard C++ Standard Library

## Integration

1. Copy `Logger.h` and `Logger.cpp` into your project directory.
2. Include `Logger.h` in your source files.
3. Compile `Logger.cpp` along with your project source.

## Usage

### API Reference

- **`void setDirectory(const std::string& directory)`**
  Sets the output directory for log files. Defaults to `../data/`.

- **`bool createLogFile(const std::string& fileKey, const std::vector<std::string>& nameParts)`**
  Registers a new log file.
  - `fileKey`: Unique identifier for the file (e.g., "error").
  - `nameParts`: List of strings to construct the filename (joined by `_`).

- **`void enableTimestamp(bool enable)`**
  If enabled, appends the current date and time to all filenames.

- **`bool buildAndOpen()`**
  Creates the directory and opens all registered files. Must be called before logging.

- **`void log(const std::string& fileKey, const std::string& data)`**
  Writes a string to the specified file. Adds a newline automatically. Thread-safe.

- **`void flush(const std::string& fileKey)`**
  Force flushes the buffer of a specific file to disk.

- **`void close()`**
  Manually closes all open log files. Included in the destructor.

### Basic Example

```cpp
#include "Logger.h"
#include <vector>

int main() {
    Logger logger;

    // 1. Setup Directory
    logger.setDirectory("./logs");

    // 2. Enable Timestamps (Optional)
    // Files will look like: system_metrics_20231210_120000.txt
    logger.enableTimestamp(true);

    // 3. Create Log Files
    // Key: "sensor" -> Filename parts: "robot", "data" -> "robot_data"
    logger.createLogFile("sensor", {"robot", "data"});
    logger.createLogFile("debug", {"app", "debug"});

    // 4. Initialize and Open Files
    if (!logger.buildAndOpen()) {
        std::cerr << "Failed to initialize logger." << std::endl;
        return -1;
    }

    // 5. Write Logs
    // The logger is thread-safe so you can call this from multiple threads.
    logger.log("sensor", "timestamp, x, y, z");
    logger.log("sensor", "1001, 0.5, 0.1, 9.8");
    logger.log("debug", "System initialized successfully.");

    // Files are automatically closed when logger goes out of scope.
    return 0;
}
```


## License

This project is open-source. Feel free to use and modify it as needed.
