# 需求分析文档

## 业务流图

![alt text](../assets/image.png)

## 数据流图

![alt text](../assets/image2.png)

## 数据词典

### 系统状态

- `time` 当前时间戳
- `username` 当前登录的用户

### 用户信息

- `character` 用户权限
- `username` 用户名

### 书本信息

*检索书本时使用。*

- `ISBN` ISBN 唯一标识
- `author` 作者
- `keyword` 关键词
- `bookname` 书本名字
- `quantity` 存货数量
- `price` 单价

### 财务信息

- `time` 时间戳
- `username` 用户名
- `type` 子项包括：
  - `in` 进账（卖出）
  - `out` 出账（进货）
- `ISBN` ISBN
- `quantity` 数量
- `price` 价格

### 操作信息

- `time` 时间戳
- `username` 用户名
- `operation_type` 子项包括：
  - `find` 查询对应书本
  - `buy` 购买书本
  - `stock` 进货
  - `entry` 录入信息
  - `modify` 修改信息
  - `register` 注册用户以及权限组
- `source` 子项记录原本操作指令，便于调用与复原

## 功能说明

### 终端交互模块

- 功能：用户输入接口。
- 输入：给定指令。
- 输出：
  - 提供信息给书本信息 / 财务管理 / 系统管理等模块。
  - 反馈给用户的操作情况，例如：告知用户是否成功添加用户等。
  - 书店系统状态更新。
- 处理：解析指令，并据此调用相关功能。

### 书本信息模块

- 功能：维护书本的基本信息创建与删改查。
- 输入：书本的基本信息创建与删改查要求。
- 输出：
  - 更新文件。
  - 提供给用户书本信息。
- 处理：维护书本信息系统。

### 财务管理模块

- 功能：记录进账出账情况，提供给店主查日志功能。
- 输入：进货 / 卖出情况。
- 输出：
  - 更新文件。
  - 提供给用户财务信息。
- 处理：维护财务账单系统。

### 操作管理模块

- 功能：记录每位用户进行了什么操作，并提供查询功能。
- 输入：操作指令原文，或是查找指令。
- 输出：
  - 更新文件。
  - 提供给用户操作信息。
- 处理：维护操作历史使得可追溯。

### 系统管理模块

- 功能：查询系统级别数据（系统日志），以及系统登录态的维护。
- 输入：查询系统日志指令。
- 输出：系统日志。
- 处理：维护系统事件使得可追溯。

## 用户交互设计

### 初始化与用户登录

- `init` 初始化书店（程序开始自动执行）
- `login [username]` 用户登录

### 顾客操作权限

- `find [ISBN] [author] [keyword] [bookname]` 查询对应书本
- `buy [ISBN] [quantity]` 购买书本

### 店员操作权限

- `stock [ISBN] [quantity] [cost]` 进货
- `entry [ISBN] [author] [keyword] [bookname] [price]` 录入信息
- `modify [--ISBN] / [--author] / [--keyword] / [--bookname] / [price] [value]` 修改信息
- `modify [ISBN] [author] [keyword] [bookname]` 修改信息（全部修改）
- `register [username] [character]` 注册用户以及权限组

### 店长操作权限

- `info stock` 采购信息
- `info sell` 售卖信息
- `info profit` 盈利信息
- `report [username]` 查看员工工作情况
- `log` 查看系统日志