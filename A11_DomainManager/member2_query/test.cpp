
#include "DomainOperator.h"
#include <iostream>
#include <cassert>
#include <cstring>

using namespace std;

void testFindInTree(DomainOperator& op, DomainTree& tree) {
    cout << "select test" << endl;

    DomainInfo info{};
    Status result;

    result = op.findInTree(tree, "baidu.com", info);
    assert(result == Status::OK);
    assert(info.hitCount == 1);

    result = op.findInTree(tree, "baidu.com", info);
    assert(result == Status::OK);
    assert(info.hitCount == 2);
    assert(std::strcmp(info.fullDomain, "baidu.com") == 0);
    assert(std::strcmp(info.category, "search") == 0);
    assert(std::strcmp(info.ip, "192.168.1.1") == 0);

    result = op.findInTree(tree, "www.tsinghua.edu.cn", info);
    assert(result == Status::OK);

    result = op.findInTree(tree, "abc.com", info);
    assert(result == Status::ERR_NOT_FOUND);

    result = op.findInTree(tree, "edu.cn", info);
    assert(result == Status::ERR_NOT_FOUND);

    result = op.findInTree(tree, "abc.net", info);
    assert(result == Status::ERR_NOT_FOUND);

    cout << "OK" << endl;
}

void testUpdateDomain(DomainOperator& op, DomainTree& tree) {
    cout << "update test" << endl;

    DomainInfo newInfo{"baidu.com", "technology", "10.0.0.100", 100};
    DomainInfo outInfo{};
    Status result;

    result = op.updateDomain(tree, "baidu.com", newInfo);
    assert(result == Status::OK);

    result = op.findInTree(tree, "baidu.com", outInfo);
    assert(result == Status::OK);
    assert(std::strcmp(outInfo.fullDomain, newInfo.fullDomain) == 0);
    assert(std::strcmp(outInfo.category, newInfo.category) == 0);
    assert(std::strcmp(outInfo.ip, newInfo.ip) == 0);
    assert(outInfo.hitCount == newInfo.hitCount + 1);

    result = op.updateDomain(tree, "abc.com", newInfo);
    assert(result == Status::ERR_NOT_FOUND);

    result = op.updateDomain(tree, "edu.cn", newInfo);
    assert(result == Status::ERR_NOT_FOUND);

    result = op.findInTree(tree, "google.com", outInfo);
    assert(result == Status::OK);
    assert(outInfo.hitCount == 1);
    assert(std::strcmp(outInfo.ip, "192.168.1.4") == 0);

    cout << "OK" << endl;
}

// 测试统计
void testGetStats(DomainOperator& op, DomainTree& tree) {
    cout << "count test" << endl;

    int total = 0;
    int height = 0;

    Status result = op.getStats(tree, total, height);

    assert(result == Status::OK);
    assert(total == 6);
    assert(height == 5);

    cout << "Domain number: " << total << endl;
    cout << "Domain tree height: " << height << endl;

    result = op.getStats(tree, total, height);

    assert(result == Status::OK);
    assert(total == 6);
    assert(height == 5);

    cout << "OK" << endl;
}

void testRemoveDomain(DomainOperator& op, DomainTree& tree) {
    cout << "delete test" << endl;
    DomainInfo info{};
    Status result;
    int total, height;

    result = op.removeDomain(tree, "abc.com");
    assert(result == Status::ERR_NOT_FOUND);

    result = op.removeDomain(tree, "map.baidu.com");
    assert(result == Status::OK);

    result = op.findInTree(tree, "map.baidu.com", info);
    assert(result == Status::ERR_NOT_FOUND);

    result = op.findInTree(tree, "www.baidu.com", info);
    assert(result == Status::OK);

    result = op.findInTree(tree, "baidu.com", info);
    assert(result == Status::OK);

    result = op.getStats(tree, total, height);
    assert(result == Status::OK);
    assert(total == 5);
    assert(height == 5);

    result = op.removeDomain(tree, "map.baidu.com");
    assert(result == Status::ERR_NOT_FOUND);

    result = op.removeDomain(tree, "baidu.com");
    assert(result == Status::OK);

    result = op.findInTree(tree, "baidu.com", info);
    assert(result == Status::ERR_NOT_FOUND);

    result = op.findInTree(tree, "www.baidu.com", info);
    assert(result == Status::ERR_NOT_FOUND);

    result = op.findInTree(tree, "google.com", info);
    assert(result == Status::OK);

    result = op.getStats(tree, total, height);
    assert(result == Status::OK);
    assert(total == 3);
    assert(height == 5);

    result = op.removeDomain(tree, "www.tsinghua.edu.cn");
    assert(result == Status::OK);

    result = op.getStats(tree, total, height);
    assert(result == Status::OK);
    assert(total == 2);
    assert(height == 4);

    result = op.findInTree(tree, "tsinghua.edu.cn", info);
    assert(result == Status::OK);

    result = op.removeDomain(tree, "tsinghua.edu.cn");
    assert(result == Status::OK);

    result = op.getStats(tree, total, height);
    assert(result == Status::OK);
    assert(total == 1 && height == 3);

    result = op.removeDomain(tree, "google.com");
    assert(result == Status::OK);

    result = op.getStats(tree, total, height);
    assert(result == Status::OK);
    assert(total == 0);
    assert(height == 1);

    result = op.removeDomain(tree, "google.com");
    assert(result == Status::ERR_NOT_FOUND);

    result = op.removeDomain(tree, nullptr);
    assert(result == Status::ERR_NOT_FOUND);

    cout << "OK!" << endl;
}

void initTestTree(DomainTree& tree) {
    const DomainInfo testData[] = {
        {"baidu.com",           "search",    "192.168.1.1", 0},
        {"www.baidu.com",       "search",    "192.168.1.2", 0},
        {"map.baidu.com",       "map",       "192.168.1.3", 0},
        {"google.com",          "search",    "192.168.1.4", 0},
        {"tsinghua.edu.cn",     "education", "192.168.1.5", 0},
        {"www.tsinghua.edu.cn", "education", "192.168.1.6", 0}
    };

    for (auto& info : testData) {
        Status result = tree.insertDomain(info);
        assert(result == Status::OK);
    }
}

int main() {
    for (auto test : {testFindInTree, testUpdateDomain, testGetStats, testRemoveDomain}) {
        DomainTree tree;
        DomainOperator op;
        initTestTree(tree);
        test(op, tree);
    }
    cout << "all is well" << endl;
    return 0;
}
