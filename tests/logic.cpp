#include "../Project1_Waterfall/src/water_line.h"
#include "../Project3_Maze/Visualizer/src/maze.h"
#include "../Week03_CPP_Class/Assignment/str.h"
#include "../Week03_CPP_Class/Practice/RangeArray.h"
#include "../Week04_Template/Stack.h"
#include <cassert>
#include <cstring>
#include <fstream>
#include <sstream>

int main(int argc, char **argv) {
    if (argc == 2) {
        std::ifstream file(argv[1]);
        Maze m;
        assert(m.load(file));
        assert(m.search(false));
        auto path = m.path;
        assert(m.search(true));
        assert(path.size() == m.path.size());
        for (size_t i = 0; i < path.size(); i++)
            assert(path[i].x == m.path[i].x && path[i].y == m.path[i].y);
        return 0;
    }

    Str buffer(10), zero(""), reserved(buffer);
    assert(buffer.length() == 0 && zero.length() == 0 && reserved.length() == 0);
    std::strcpy(buffer.contents(), "0123456789");
    assert(buffer.length() == 10);
    buffer.contents()[3] = 0;
    reserved = buffer;
    buffer = buffer;
    assert(buffer.length() == 3 && reserved.length() == 3 && !reserved.compare("012"));
    reserved = "";
    assert(!reserved.length() && buffer.length() == 3);
    Str a("hello"), b(a);
    a = a;
    a = a.contents() + 1;
    assert(!a.compare("ello") && !b.compare("hello"));
    a = b;
    b.contents()[0] = 'H';
    assert(a.compare(b) != 0);
    RangeArray arr(-2, 2);
    arr[-2] = 5;
    auto copy = arr;
    arr[-2] = 0;
    assert(copy[-2] == 5);
    try { arr[3] = 0; assert(false); } catch (const std::out_of_range&) {}
    try { RangeArray invalid(3, 1); assert(false); } catch (const std::invalid_argument&) {}
    LinkedList<int> queue;
    Stack<int> stack;
    for (LinkedList<int>* list : {&queue, static_cast<LinkedList<int>*>(&stack)}) {
        int x;
        assert(!list->Delete(x));
        list->Insert(1);
        list->Insert(2);
        assert(list->Delete(x) && x == (list == &queue ? 1 : 2));
        assert(list->GetSize() == 1);
    }

    WaterLine water;
    std::istringstream scene("2 8 8 4 10 6 5 0 2 1 2 1");
    assert(water.load(scene, 20, 20));
    water.calculate_path(0, 20);
    assert(water.path.size() == 6 && water.path[1].y1 == 3);
    assert(water.path.back().x1 == 4 && water.path.back().y1 == 20);
    for (const char *s : {"", "1 1 1 1 3 1 2 2", "0 0", "0 1 50 50", "0 1 2 2 extra"}) {
        std::istringstream bad(s);
        assert(!water.load(bad, 20, 20) && water.path.size() == 6);
    }
    std::istringstream empty("0 1 1 1");
    assert(water.load(empty, 20, 20) && water.path.empty());
    water.calculate_path(0, 20);
    assert(water.path.size() == 2);

    std::istringstream two("0 2 1 1 3 3");
    assert(water.load(two, 20, 20));
    for (int j = 0; j < 4; ++j) {
        water.calculate_path(water.selection, 20);
        water.select(1);
        assert(water.selection == j % 2 && !water.path.empty());
        water.stop();
        water.select(-1);
        assert(water.selection != j % 2);
    }
    water.select(1);
    water.calculate_path(1, 20);
    std::istringstream reload("0 1 4 4");
    assert(water.load(reload, 20, 20) && water.selection == 0 && water.path.empty());

    Maze maze;
    std::istringstream blocked("+-+-+\n|   |\n+-+-+\n| | |\n+-+-+\n");
    assert(maze.load(blocked) && !maze.search(false) && !maze.search(true));
    std::istringstream ragged("+-+\n| |\n+");
    assert(!maze.load(ragged));
    std::istringstream cycle("+-+-+\n|   |\n+ + +\n|   |\n+-+-+\n");
    assert(maze.load(cycle) && maze.search(true) && maze.path.size() == 3);
}
