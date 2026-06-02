#include "DependencyManager.h"
#include <unordered_map>
#include <queue>
using namespace std;

bool DependencyManager::canRun(Task* task, const vector<Task*>& allTasks) {
    vector<int> deps = task->getDependencies();
    if (deps.empty()) return true;
    
    unordered_map<int, TaskStatus> statusMap;
    for (Task* t : allTasks) {
        statusMap[t->getId()] = t->getStatus();
    }
    
    for (int depId : deps) {
        auto it = statusMap.find(depId);
        if (it == statusMap.end()) return false;
        if (it->second != TaskStatus::DONE) return false;
    }
    return true;
}

bool DependencyManager::hasCycle(const vector<Task*>& tasks) {
    // граф
    unordered_map<int, vector<int>> graph;
    unordered_map<int, int> inDegree;
    
    for (Task* t : tasks) {
        int id = t->getId();
        inDegree[id] = 0;
        graph[id] = {};
    }
    
    for (Task* t : tasks) {
        int id = t->getId();
        for (int dep : t->getDependencies()) {
            graph[dep].push_back(id);
            inDegree[id]++;
        }
    }

    // топологическая сортировка (алгоритм Кана)
    queue<int> q;
    for (auto& p : inDegree) {
        if (p.second == 0) q.push(p.first);
    }
    
    int visited = 0;
    while (!q.empty()) {
        int current = q.front(); q.pop();
        visited++;
        for (int neighbor : graph[current]) {
            if (--inDegree[neighbor] == 0) {
                q.push(neighbor);
            }
        }
    }
    
    // Если посетили не все вершины — есть цикл
    return visited != tasks.size();
}