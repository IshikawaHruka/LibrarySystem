# 图书馆管理系统

基于 C++ 面向对象（继承 + 多态 + 虚函数）实现的图书馆管理系统，使用 Visual Studio 工程（`LibrarySystem.sln`）。

## 功能

| 序号 | 功能 | 说明 |
| --- | --- | --- |
| 1~5 | 图书管理 | 添加、总览、搜索、修改、删除图书 |
| 6~8 | 借阅管理 | 借书、还书、查看某位读者已借图书 |
| 9 | 录入信息 | 录入学生 / 教师信息，学号/工号不可重复 |
| 10 | 查看人员 | 查看全部已录入人员及其借阅情况 |
| 11 | 删除人员 | 按学号/工号删除人员，仍有未还图书时禁止删除 |

## 类设计

- `Person`（抽象基类）→ `Student` / `Teacher`
- `Book`（基类）→ `Novel` / `Textbook` / `Magazine` / `Others`

## 编译运行

用 Visual Studio 打开 `LibrarySystem.sln` 直接编译运行。

数据保存在 **exe 同目录**下的 `library_data.txt`：程序启动时自动加载，退出（选择 0）时自动保存。

`LibrarySystem/library_data.txt` 是一份演示数据（3 本书 + 3 位读者，其中两本已借出），
编译时会自动复制到输出目录（`x64\Debug`），所以编译完直接启动就能看到数据。

- 想恢复成这份演示数据：把 `LibrarySystem/library_data.txt` 重新复制到 `x64\Debug\` 覆盖同名文件；
- 想从空库开始：把 `x64\Debug\library_data.txt` 删掉（或改名）再启动。
