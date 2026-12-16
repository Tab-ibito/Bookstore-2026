# Bookstore 总体设计文档

Bookstore (ACM Class 2026 年级课程大作业) / By `Tab_1bit0`

## 程序功能概述

本项目使用 C++ 语言维护一个书店管理系统，用于向店家和顾客提供图书检索与购买相关服务。

## 主体逻辑说明

```text
src/
├── main.cpp                 # 程序入口：命令行循环读入、指令分发与统一异常处理
├── bookstore.cpp            # Bookstore 顶层业务调度实现（帐户/图书/财务/日志）
├── account.cpp              # AccountManager 帐户系统与登录栈管理实现
├── character.cpp            # Character 帐户实体类实现
├── book.cpp                 # Book 图书实体类与筛选/修改逻辑实现
├── logger.cpp               # Logger 财务流水与操作日志读写/报表输出实现
└── include/
    ├── parser.hpp           # parser（整行分词与参数拆解）与 validator（字段合法性校验）
    ├── bookstore.hpp        # Bookstore 顶层控制器类声明
    ├── account.hpp          # AccountManager 帐户管理器类声明
    ├── character.hpp        # Character 帐户数据结构声明
    ├── book.hpp             # Book 图书数据结构声明
    ├── db_manager.hpp       # DBManager<T> 磁盘块状链表存储
    └── logger.hpp           # Logger 财务与日志管理类声明
```

## 功能设计

- 程序交互入口 `main.cpp`: 与用户交互
- 分词器和字段检查 `main.cpp` `parser.cpp`：检查指令输入是否符合要求
- 顶层调度 `bookstore.cpp`：负责调度 `Logger` `AccountManager` 等模块
- 数据库管理 `db_manager.hpp` 负责磁盘二进制文件的读写
- 账号与用户系统 `account.cpp` `character.cpp`：负责管理账号登录，以及存储账号信息
- 书本管理系统 `bookstore.cpp` `book.cpp` 负责存储管理书本
- 日志与财务系统 `logger.cpp` 负责记录

![alt text](../assets/image3.png)

## 数据库设计

本项目需要用本地文件存储的数据，以及存储方式：

| 数据项      |   存储方式   |        存储文件                |
| ----------- | ------- | --------------------------------- |
| 账号信息 `Character`      |  块状链表，二进制文件  |  `users.dat`             |
| 书本信息 `Book`     |  块状链表，二进制文件   |  `books.dat`            |
|   财务开支    |   顺序存储，文本文件 | `finance.dat`              |
|   系统日志    |   顺序存储，文本文件 | `log.dat`              |

## 类、结构体设计

### 类设计

| 名称 | 主要字段 | 主要方法 |
| :--- | :--- | :--- |
| `Bookstore` | `accountManager`（帐户管理）、`bookDatabase`（图书存储）、`logger`（日志与财务）、`income` / `totalCost`（收支统计） | `login` / `logout` / `signup` / `addUser` / `modifyPassword` / `deleteUser`（帐户业务）；`show` / `buy` / `select` / `modifyBook` / `import`（图书业务）；`showFinance` / `showLog` / `showFinereport` / `showEmployee`（财务与日志） |
| `AccountManager` | `loginStack`（嵌套登录栈）、`selected`（各登录态选中图书 ISBN）、`database`（用户磁盘块链）、`OWNER` / `SELLER` / `GUEST` / `VISITOR`（权限常量） | `login` / `logout`（登录登出）、`signup` / `addUser` / `deleteUser`（增删帐户）、`modifyPassword`（改密）、`isLogged` / `currentUser` / `currentSelected` / `flushSelected`（状态维护） |
| `Character` | `userID[31]`（帐户 ID，主键）、`password[31]`（密码）、`privilege`（权限等级）、`username[31]`（用户名） | `key`（返回 `userID`）、`getPassword` / `setPassword`（读写密码）、`getPrivilege`（获取权限） |
| `Book` | `ISBN[21]`（书号，主键）、`bookname[61]`（书名）、`author[61]`（作者）、`keyword[61]`（关键词）、`quantity`（库存）、`price`（单价，单位分） | `key`（返回 `ISBN`）、`meet`（条件筛选匹配）、`modify`（更新属性）、`buy` / `import`（库存增减）、`showPrice`（两位小数格式化） |
| `DBManager<T>` | `file`（二进制数据文件流）、`meta`（文件元信息） | `insert`（有序插入与满块分裂）、`load` / `hasKey`（按键查找）、`modify`（原地修改）、`remove`（删除与小块合并）、`show`（有序条件遍历） |
| `Logger` | `file`（文件流）、`financePath`（财务文件路径）、`logPath`（日志文件路径） | `readFinance` / `writeFinance`（读写收支流水）、`writeLog` / `printLog`（读写操作日志）、`printFinereport` / `printEmployee`（筛选输出报表） |

### 结构体设计

| 名称 | 主要字段 |
| :--- | :--- |
| `Meta` | `head`（首块编号）、`blockCnt`（已分配块数）、`freeHead`（空闲块链表头） |
| `BlockHead<T>` | `next`（后继块编号）、`size`（块内元素个数）、`min_e` / `max_e`（块内最小/最大元素） |
| `Block<T>` | `head`（块头信息 `BlockHead<T>`）、`block[BLOCK_SIZE]`（有序定长数据数组） |

## 其他补充说明

块状链表的具体细节：

- 二进制文件包括头部元数据 `Meta` 以及存储分块 `Block` 构成。
- 块状链表的维护：
  - 每个块 `BLOCK_SIZE = 400`
  - 首次创建时需要改写 `Meta` 的 `head` 字项，开辟一个新的块
  - 后续插入时不主动开新块，遍历所有块找到第一个 `target <= max_e` 的块插入，或者插到最后一个块的最后
  - 块满时触发**裂块**：
    - 分成两个 `BLOCK_SIZE / 2` 大小的块，与其余块关系不变
    - 使用 `memmove` 等方法直接对内存批量操作
  - 删除操作：
    - 将对应值从块中删除
    - 如果块空：
      - 释放此时的块，加入 `freeHead` 空闲链表
      - 如果块没空，尝试与后面的块进行合并操作，防止碎片过多。
  - 块的分配：
    - 优先从空闲链表分配，否则新开一块，增大二进制文件大小。
  - 块的查找：
    - 每个块都有独立 `id`，通过 `id` 确定块开始位置在文件中的偏移量，从而读取信息。