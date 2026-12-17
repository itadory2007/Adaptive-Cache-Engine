#include <cassert>
#include <cstdio>
#include <iostream>
#include <vector>



#include "../Workload/headers/RequestGenerator.hpp"

#include "../Workload/headers/RepeatedHotSet.hpp"

#include "../Workload/headers/SequentialScan.hpp"

#include "../Workload/headers/ChangingHotSet.hpp"

#include "../Workload/headers/WorkloadFile.hpp"
#include "../Workload/headers/WorkloadRunner.hpp"
#include "../Workload/headers/WorkloadSession.hpp"
#include "../Cache/headers/Cache.hpp"

#include "../Cache/headers/FIFO.hpp"


void checkSeedConsistency(){
    RequestGenerator firstGen(17);
    RequestGenerator secondGen(17);


    auto firstBatch = firstGen.generateRandom(25, 6);
    auto secondBatch = secondGen.generateRandom(25, 6);


    assert(firstBatch.size() == 25);
    assert(secondBatch.size() == 25);


  
    for (size_t idx = 0; idx < firstBatch.size(); idx++) {
        assert(firstBatch[idx].operation == secondBatch[idx].operation);

        assert(firstBatch[idx].key == secondBatch[idx].key);

        assert(firstBatch[idx].value == secondBatch[idx].value);
    }
    std::cout << "checkSeedConsistency passed\n";
}


void checkScanSequence(){
    SequentialScan scan(5);
    auto items = scan.generate(12);

    assert(items.size() == 12);
    assert(items[0].key == "K5");
    assert(items[11].key == "K16");

    for (const auto& item : items){
        assert(item.operation == Operation::GET);

    }

    std::cout << "checkScanSequence passed\n";

}

void checkHotSetKeys(){
    RepeatedHotSet hot(3, 13);
    auto items = hot.generate(24);


    assert(items.size() == 24);
    for (const auto& item : items){
        assert(item.operation == Operation::GET);
       

        assert(item.key == "K1" || item.key == "K2" || item.key == "K3");
    }

    std::cout << "checkHotSetKeys passed\n";
}


void checkHotSetShift() {
    ChangingHotSet shift(2, 20, 8);

    auto items = shift.generate(18);

    assert(items.size() == 18);
    for (const auto& item : items){
        assert(item.operation == Operation::GET);
    }
    std::cout << "checkHotSetShift passed\n";
}


void checkSaveAndLoadFile(){

    const std::string tempFile = "sample_workload_check.txt";

    RequestGenerator gen(31);

    auto savedList = gen.generateRandom(14, 4);

    bool writeOk = WorkloadFile::save(tempFile, savedList);
    assert(writeOk == true);


    std::vector<Request> loadedList;

    bool readOk = WorkloadFile::load(tempFile, loadedList);
    assert(readOk == true);

    assert(loadedList.size() == savedList.size());


    for (size_t idx = 0; idx < savedList.size(); idx++) {

        assert(loadedList[idx].operation == savedList[idx].operation);

        assert(loadedList[idx].key == savedList[idx].key);

        assert(loadedList[idx].value == savedList[idx].value);
    }


 
    std::remove(tempFile.c_str());
    std::cout << "checkSaveAndLoadFile passed\n";
}

void checkRunnerAndSession(){

    Cache cache(4, std::make_unique<FIFO>());
    WorkloadSession session(23);



    session.seed(23, 16, 5);
    assert(session.getCurrentRequests().size() == 16);


    ReplayStats stats = session.replayCurrent(cache);
    assert(stats.total == 16);

    std::cout << "checkRunnerAndSession passed\n";
}


int main() {
    checkSeedConsistency();

    checkScanSequence();

    checkHotSetKeys();

    checkHotSetShift();

    checkSaveAndLoadFile();

    checkRunnerAndSession();

    std::cout << "*** All workload tests passed ***\n";
    return 0;
}