# P2P Chat Application (C++ / Linux)

Ứng dụng chat **Peer-to-Peer (P2P)** viết bằng **C++17** trên Linux.  
Mỗi tiến trình vừa đóng vai trò **Server (lắng nghe)**, vừa là **Client (kết nối tới peer khác)**.  
Các peer có thể kết nối trực tiếp và gửi tin nhắn TCP song song.

---

## 1️⃣ Mục tiêu

- Thực hành **lập trình mạng TCP (POSIX socket)**.  
- Áp dụng **OOP + Design Patterns** (Singleton, Command).  
- Quản lý đa luồng: **server thread**, **CLI thread**, **per-connection thread**.  
- Tuân thủ chuẩn code sạch, dễ mở rộng.

---

## 2️⃣ Kiến trúc hệ thống

### Cấu trúc thư mục
```
src/
 ├── main.cpp
 ├── ChatServer.h / ChatServer.cpp
 ├── Connection.h / Connection.cpp
 ├── ConnectionManager.h / ConnectionManager.cpp
 ├── CommandParser.h / CommandParser.cpp
 ├── Command.h / Command.cpp
 └── Utils.h / Utils.cpp
```

### Mối quan hệ lớp (tóm tắt UML)

```
 ChatServer → ConnectionManager (Singleton) → Connection
     │                                   ▲
     │ uses                              │
     └──────────── CommandParser ────────┘
                        │
                        ▼
                     ICommand
            (connect, send, list, ...)
```

---

## 3️⃣ Chức năng chính

| Lệnh | Cú pháp | Mô tả |
|------|----------|-------|
| `connect` | `connect <IP> <PORT>` | Kết nối tới một peer khác |
| `list` | `list` | Liệt kê các kết nối đang hoạt động |
| `send` | `send <ID> <MESSAGE>` | Gửi tin nhắn đến peer có ID tương ứng |
| `terminate` | `terminate <ID>` | Đóng kết nối đến peer |
| `myip` | `myip` | Hiển thị IP của peer hiện tại |
| `myport` | `myport` | Hiển thị port đang lắng nghe |
| `help` | `help` | Hiển thị danh sách lệnh |
| `exit` | `exit` | Đóng toàn bộ kết nối và thoát chương trình |

---

## 4️⃣ Cơ chế hoạt động

- Khi chạy:  
  ```
  ./chat_app <IP> <PORT>
  ```
  → tạo `ChatServer` lắng nghe port này.  
  → khởi tạo `ConnectionManager` (Singleton).  
  → CLI chờ nhập lệnh.

- Mỗi peer có thể:
  - **connect** đến peer khác (client mode).  
  - **accept** kết nối từ peer khác (server mode).  
  - Mỗi kết nối chạy trên **thread riêng**, nhận/gửi tin song song.

---

## 5️⃣ Mô hình đa luồng

| Thread | Chức năng |
|---------|------------|
| CLI Thread | Nhập lệnh từ người dùng |
| Server Thread | Lắng nghe và accept kết nối mới |
| Connection Thread | Nhận tin nhắn từ từng peer |

---

## 6️⃣ Build & Run

### Biên dịch
```bash
mkdir build
cd build
cmake ..
make
```

### Chạy thử
```bash
# Terminal 1
./chat_app 127.0.0.1 8000

# Terminal 2
./chat_app 127.0.0.1 8001
connect 127.0.0.1 8000
send 1 Hello from peer 8001!
```

Kết quả tại Terminal 1:
```
[From 1 (127.0.0.1:8001)] Hello from peer 8001!
```

---

## 7️⃣ Thành phần chính

| Lớp | Vai trò |
|------|----------|
| **ChatServer** | Mở socket, bind, listen, accept |
| **Connection** | Đại diện 1 peer, quản lý socket, gửi/nhận tin |
| **ConnectionManager** | Singleton quản lý danh sách connection, thread-safe |
| **CommandParser** | Nhận & thực thi lệnh từ người dùng |
| **Command** | Mỗi lệnh CLI là 1 lớp con riêng (Command Pattern) |
| **Utils** | Hàm tiện ích: log, split, v.v. |

---

## 8️⃣ Nguyên tắc code

- Kiểm tra toàn bộ lỗi từ `socket()`, `bind()`, `connect()`, `recv()`, `send()`.  
- Không dùng con trỏ thô, dùng `std::shared_ptr` cho Connection.  
- RAII: socket tự đóng khi đối tượng bị hủy.  
- Dùng `std::mutex` để bảo vệ dữ liệu chia sẻ.

---

**Ngôn ngữ:** C++17  
**Hệ điều hành:** Linux (POSIX)  
**Mục tiêu:** Training về Socket, Multithreading, và Design Pattern.
