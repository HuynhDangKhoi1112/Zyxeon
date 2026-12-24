[![Logo Zyxeon](https://github.com/user-attachments/assets/07d29fac-3bd4-4d96-9eb2-09a61b13fbcf)](#zyxeon)

# Zyxeon

Zyxeon là một ngôn ngữ lập trình hướng đến sự an toàn, dễ đọc, dễ học và tốc độ cao.

Dự án vẫn đang ở giai đoạn phát triển rất sớm. Trình biên dịch hiện hỗ trợ
gán số nguyên và biến, câu lệnh xuất, kiểm tra ngữ nghĩa và backend LLVM IR.

## Biên dịch và chạy

Cần có CMake, trình biên dịch C++, các tệp phát triển LLVM kèm `llvm-config`,
và Clang để chuyển LLVM IR thành chương trình native.

```sh
cmake -S . -B build
cmake --build build
./build/zyxc
clang output.ll -o zyxeon_program
./zyxeon_program
```

Khi chạy, `zyxc` ghi LLVM IR vào `output.ll`. Chương trình mẫu sẽ in `1000`
khi chạy tệp thực thi được tạo từ IR.

Cú pháp hiện được hỗ trợ:

```text
let count = 1000
let copy = count
out copy
```

## Mục tiêu của chúng tôi

Phát triển Zyxeon thành một ngôn ngữ lập trình có thể sử dụng được qua các cột mốc:

- [x] Bộ phân tích từ vựng (lexer)
- [x] Bộ phân tích cú pháp (parser)
- [x] Phân tích ngữ nghĩa (semantic analysis)
- [x] Backend LLVM
- [ ] Bản beta
- [ ] Bản phát hành đầu tiên 0.1

## Đóng góp

Chúng tôi hoan nghênh các đóng góp, đề xuất và thảo luận kỹ thuật khi dự án tiếp tục
phát triển.

## Giấy phép

Xem tệp [LICENSE](LICENSE) để biết thông tin về giấy phép.
