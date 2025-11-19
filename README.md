# Car Racing Game - OOP Version

Dự án game đua xe được refactor sử dụng Object-Oriented Programming (OOP) với SFML 2.6.

## Cấu trúc dự án

### Classes chính:
- **Car**: Quản lý xe người chơi và xe đối thủ
- **Track**: Quản lý đường đua, background, collision detection và audio
- **GameManager**: Quản lý toàn bộ game logic và STL containers

### STL được sử dụng:
- `vector<Car>`: Quản lý danh sách xe đối thủ
- `map<string, int>`: Lưu trữ thống kê game (score, highscore, level, lives, etc.)
- `queue<PowerUp>`: Quản lý hàng đợi power-ups xuất hiện
- `set<int>`: Theo dõi các mốc điểm achievement đã đạt được
- `stack<string>`: Quản lý messages hiển thị theo LIFO
- `string`: Xử lý text và file paths

### File/Exception Handling:
- `config.json`: Lưu cấu hình game (borders, speeds, resources)
- Exception handling cho việc load textures và resources

## Cấu trúc files:

```
Game/
├── main.cpp              // Chỉ gọi hàm GameManager (clean main)
├── GameManager.h/.cpp    // Class chính quản lý game và STL containers
├── Car.h/.cpp            // Class Car cho xe người chơi và đối thủ
├── Track.h/.cpp          // Class Track cho đường đua và game logic
├── config.json           // File cấu hình game
├── cars/                 // Textures cho xe và background
├── sound/                // Audio files
├── font/                 // Font files
└── Game.vcxproj          // Visual Studio project file
```

## Tính năng chính:

### Class Car:
- Quản lý vị trí và di chuyển của xe
- Collision detection
- Phân biệt xe người chơi và xe đối thủ
- Boundary checking

### Class Track:
- Scrolling background
- Audio management (game music, crash sound)
- Score display và game over screen
- Configuration loading/saving
- Random positioning cho xe đối thủ

### Class GameManager:
- **map<string, int>**: Quản lý thống kê game (score, highScore, level, lives, powerUpsCollected)
- **queue<PowerUp>**: Hàng đợi power-ups xuất hiện trong game
- **set<int>**: Theo dõi các mốc điểm achievement (10, 25, 50, 100, 200 points)
- **stack<string>**: Messages hiển thị theo thứ tự LIFO
- **vector<Car>**: Danh sách xe đối thủ
- Quản lý toàn bộ game loop và logic

### Exception Handling:
- Try-catch blocks cho resource loading
- Error handling cho file I/O operations
- Runtime error reporting

## Cách chạy:

1. Đảm bảo SFML 2.6 đã được cài đặt và cấu hình trong Visual Studio
2. Thư viện SFML phải được đặt trong folder `library/` tại solution level
3. Compile và chạy project trong Visual Studio 2022

## Điều khiển:
- **Mũi tên**: Di chuyển xe
- **Space/Enter**: Restart sau khi game over

## Cấu hình:
Chỉnh sửa `config.json` để thay đổi:
- Borders của track
- Game speed settings
- Resource paths
- Car dimensions

## Yêu cầu hệ thống:
- Visual Studio 2022

## Yêu cầu hệ thống:
- SFML 2.6
- C++17 standard
- Windows 10/11

## Build Configuration:
- Debug: Sử dụng SFML debug libraries (*-d.lib)
- Release: Sử dụng SFML release libraries (*.lib)

## Link demo game Youtube:
- https://youtu.be/fzqxzpwJYCY
