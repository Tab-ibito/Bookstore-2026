#pragma once

#include <cstring>
#include <fstream>
#include <iostream>
#include <string>

constexpr int BLOCK_SIZE = 400;

template <typename T>
struct BlockHead {
    int next = -1;
    int size = 0;
    T max_e, min_e;
};

template <typename T>
struct Block {
    BlockHead<T> head;
    T block[BLOCK_SIZE];
};

struct Meta {
    int head = -1;
    int blockCnt = 0;
    int freeHead = -1;
};

template <typename T>
class DBManager {
    private:
    std::fstream file;
    Meta meta;

    std::streamoff blockOffset(int id) const {
        // 对应 id 块的偏移量
        return static_cast<std::streamoff>(sizeof(Meta)) +
               static_cast<std::streamoff>(id) * static_cast<std::streamoff>(sizeof(Block<T>));
    }

    void readMeta() {
        file.seekg(0, std::ios::beg);
        file.read(reinterpret_cast<char*>(&meta), sizeof(Meta));
    }

    void writeMeta() {
        file.seekp(0, std::ios::beg);
        file.write(reinterpret_cast<const char*>(&meta), sizeof(Meta));
    }

    void readHead(int id, BlockHead<T>& h) {
        file.seekg(blockOffset(id), std::ios::beg);
        file.read(reinterpret_cast<char*>(&h), sizeof(BlockHead<T>));
    }

    void writeHead(int id, const BlockHead<T>& h) {
        file.seekp(blockOffset(id), std::ios::beg);
        file.write(reinterpret_cast<const char*>(&h), sizeof(BlockHead<T>));
    }

    void readBlock(int id, Block<T>& b) {
        file.seekg(blockOffset(id), std::ios::beg);
        file.read(reinterpret_cast<char*>(&b), sizeof(Block<T>));
    }

    void writeBlock(int id, const Block<T>& b) {
        file.seekp(blockOffset(id), std::ios::beg);
        file.write(reinterpret_cast<const char*>(&b), sizeof(Block<T>));
    }

    int allocBlock() {
        if (meta.freeHead != -1) {
            // 有已经声明并释放的空闲块
            int id = meta.freeHead;
            BlockHead<T> h;
            readHead(id, h);
            meta.freeHead = h.next;
            writeMeta();
            return id;
        }
        // 没有已经声明的空闲块
        int id = meta.blockCnt++;
        writeMeta();
        return id;
    }

    void freeBlock(int id) {
        // 释放块
        BlockHead<T> h;
        readHead(id, h);
        h.next = meta.freeHead;
        h.size = 0;
        writeHead(id, h);
        meta.freeHead = id;
        writeMeta();
    }

    public:
    // 公开的增删改查方法
    explicit DBManager(const char* path) {
        file.open(path, std::ios::in | std::ios::out | std::ios::binary);
        if (!file.is_open()) {
            // 第一次创建，初始化
            std::ofstream create(path, std::ios::binary);
            create.close();
            file.open(path, std::ios::in | std::ios::out | std::ios::binary);
            meta = Meta{};
            writeMeta();
        } else {
            // 不是第一次创建，加载
            readMeta();
        }
    }

    ~DBManager() {
        if (file.is_open()) {
            writeMeta();
            file.flush();
            file.close();
        }
    }

    bool insert(std::string& key, T value) {
        // TODO: 修改按键值插入规则
        // 应当找到第一个能使得 key < max_e 的，或者是最后一个
        int id = meta.head;
        if (id == -1) {
            // 分配一个新的块
            id = allocBlock();
            Block<T> newBlock{};
            newBlock.block[0] = value;
            newBlock.head.size = 1;
            newBlock.head.next = meta.head;
            newBlock.head.min_e = value;
            newBlock.head.max_e = value;
            writeBlock(id, newBlock);
            meta.head = id;
            writeMeta();
        } else {
            // 往已有块插入
            // 找到第一个能使得 key < max_e，或者是最后一个
            BlockHead<T> h;
            readHead(id, h);
            while (h.next != -1) {
                // 找到可插入的 id 
                if (strcmp(key.c_str(), h.max_e.key()) <= 0) break;
                id = h.next;
                readHead(id, h); 
            }
            Block<T> b;
            readBlock(id, b);
            int pos = 0;
            while (pos < b.head.size) {
                // 找插入位置
                if (strcmp(key.c_str(), b.block[pos].key()) < 0)
                    break;
                // 去重
                if (strcmp(key.c_str(), b.block[pos].key()) == 0)
                    return false;
                pos++;
            }
            memmove(b.block + pos + 1, b.block + pos, (b.head.size - pos) * sizeof(T));
            b.block[pos] = value;
            if (pos == 0) b.head.min_e = b.block[pos];
            if (pos == b.head.size) b.head.max_e = b.block[pos];
            b.head.size ++;
            writeBlock(id, b);
            // 触发上限需要分块
            if (b.head.size == BLOCK_SIZE) {
                int newId = allocBlock();
                int mid = BLOCK_SIZE / 2;

                Block<T> newBlock{};
                newBlock.head.size = mid;
                newBlock.head.next = b.head.next;
                memcpy(newBlock.block, b.block + mid, mid * sizeof(T));
                newBlock.head.min_e = newBlock.block[0];
                newBlock.head.max_e = newBlock.block[mid - 1];

                b.head.size = mid;
                b.head.max_e = b.block[mid - 1];
                b.head.next = newId;
                
                writeBlock(id, b);
                writeBlock(newId, newBlock);
            }
        }
        return true;
    }

    bool modify(std::string& key, T value) {
        // 对 key 写入 value
        int id = meta.head;
        while (id != -1) {
            BlockHead<T> h;
            readHead(id, h);
            if (std::strcmp(h.min_e.key(), key.c_str()) > 0) {
                return false;
            }
            if (std::strcmp(h.max_e.key(), key.c_str()) >= 0) {
                // 可能在块内
                Block<T> b;
                readBlock(id, b);
                for (int i = 0; i < b.head.size; ++i) {
                    if (std::strcmp(b.block[i].key(), key.c_str()) == 0) {
                        b.block[i] = value;
                        writeBlock(id, b);
                        return true;
                    }
                }
            }
            id = h.next;
        }
        return false;
    }

    bool hasKey(std::string& key) {
        // 查找有无对应 key
        int id = meta.head;
        while (id != -1) {
            BlockHead<T> h;
            readHead(id, h);
            if (std::strcmp(h.min_e.key(), key.c_str()) > 0) {
                return false;
            }
            if (std::strcmp(h.max_e.key(), key.c_str()) >= 0) {
                // 可能在块内
                Block<T> b;
                readBlock(id, b);
                for (int i = 0; i < b.head.size; ++i) {
                    if (std::strcmp(b.block[i].key(), key.c_str()) == 0) {
                        return true;
                    }
                }
            }
            id = h.next;
        }
        return false;
    }

    bool load(std::string& key, T& dest) {
        // 加载内容
        int id = meta.head;
        while (id != -1) {
            BlockHead<T> h;
            readHead(id, h);
            if (std::strcmp(h.min_e.key(), key.c_str()) > 0) {
                return false;
            }
            if (std::strcmp(h.max_e.key(), key.c_str()) >= 0) {
                // 可能在块内
                Block<T> b;
                readBlock(id, b);
                for (int i = 0; i < b.head.size; ++i) {
                    if (std::strcmp(b.block[i].key(), key.c_str()) == 0) {
                        dest = b.block[i];
                        return true;
                    }
                }
            }
            id = h.next;
        }
        return false;
    }

    bool remove(std::string& key) {
        // 移除相应键
        int id = meta.head;
        int pos = 0;
        bool found = false;
        // 查找位置
        while (id != -1) {
            BlockHead<T> h;
            readHead(id, h);
            if (std::strcmp(h.min_e.key(), key.c_str()) > 0) {
                return false;
            }
            if (std::strcmp(h.max_e.key(), key.c_str()) >= 0) {
                // 可能在块内
                Block<T> b;
                readBlock(id, b);
                while (pos < b.head.size) {
                    if (std::strcmp(b.block[pos].key(), key.c_str()) == 0) {
                        found = true;
                        break;
                    }
                    pos ++;
                }
            }
            if (found) break;
            id = h.next;
        }
        if (!found) return false;
        // 使用获取的 id, pos 信息覆盖
        Block<T> target;
        readBlock(id, target);
        if (pos < target.head.size - 1) {
            // 不是末尾元素，需要整块内存移动
            memmove(target.block + pos, target.block + pos + 1, (target.head.size - pos - 1) * sizeof(T));
        }
        target.head.size --;
        if (target.head.size > 0) {
            // 如果非空，那么更新 min 和 max 并保存 block 即可
            target.head.min_e = target.block[0];
            target.head.max_e = target.block[target.head.size - 1];
            writeBlock(id, target);
        } else {
            // 如果链表空，释放链表
            freeBlock(id);
            // 如果有必要，更新原本链表头节点
            if (meta.head == id) {
                meta.head = target.head.next;
                writeMeta();
            }
        }

        // 处理收缩合并情况
        if (target.head.next != -1) {
            Block<T> next;
            readBlock(target.head.next, next);
            if (target.head.size + next.head.size <= BLOCK_SIZE / 2) {
                // 触发合并
                memcpy(target.block + target.head.size, next.block, next.head.size * sizeof(T));
                target.head.next = next.head.next;
                target.head.max_e = next.head.max_e;
                target.head.size = target.head.size + next.head.size;
                freeBlock(target.head.next);
                writeMeta();
                writeBlock(id, target);
            }
        }
        return true;
    }

    void show(T& filter) {
        bool hasEntry = false;
        if (strlen(filter.key()) != 0) {
            // 针对某个 key 查找
            T target;
            std::string key = filter.key();
            load(key, target);
            if (target.meet(filter)) {
                std::cout << target << std::endl;
                hasEntry = true;
            }
            if (!hasEntry) std::cout << std::endl;
            return;
        }
        int id = meta.head;
        while (id != -1) {
            Block<T> b;
            readBlock(id, b);
            for (int i = 0; i < b.head.size; ++i) {
                if (b.block[i].meet(filter)) {
                    std::cout << b.block[i] << std::endl;
                    hasEntry = true;
                }
            }
            id = b.head.next;
        }
        if (!hasEntry) std::cout << std::endl;
    }

    // 调试用
    void print() {
        std::cout << std::endl;
        std::cout << "DATA:" << std::endl;
        std::cout << "======" << std::endl;
        int id = meta.head;
        while (id != -1) {
            Block<T> b;
            readBlock(id, b);
            std::cout << "BLOCK ID: " << id << " SIZE: " << b.head.size << std::endl;
            for (int i = 0; i < b.head.size; ++i) {
                std::cout << b.block[i] << std::endl;
            }
            id = b.head.next;
        }
        std::cout << "======" << std::endl;
        std::cout << std::endl;
    }
};
