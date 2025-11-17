#include <iostream>

using namespace std;

#include "fileGenerator.h"
#include "operation.h"
#include "optimizedStructure.h"
#include <fstream>
#include <sstream>
#include <chrono>
#include <thread>

vector<Operation> readFile( const string& fileName ){
    vector<Operation> res;
    ifstream inputFile( fileName );
    string line, command;
    int index, value;
    while( getline( inputFile, line ) ){
        stringstream ss(line);
        ss>>command;
        if ( command == "write" ){
            ss >> index >> value;
            res.push_back( {Operation::WRITE, index, value} );
        }
        else if ( command == "read" ){
            ss >> index;
            res.push_back( {Operation::READ, index} );
        }
        else if ( command == "string" ){
            res.push_back( {Operation::STRING} );
        }
    }
    return res;
}

void worker( OptimizedStructure& structure, const vector<Operation>& operations, 
             chrono::duration<double, milli>& duration ){
    volatile int a = 0;
    volatile int b = 0; //Потрібні щоб компілятор не "оптимізовував" операції read та string
    auto start = chrono::high_resolution_clock::now();
    for ( const auto& operation : operations ){
        switch ( operation.type ){
            case Operation::WRITE:
                structure.set( operation.index, operation.value );
                break;
            case Operation::READ:
                a += structure.get( operation.index );
                break;
            case Operation::STRING:
                b += string(structure).length();
        }
    }
    auto end = chrono::high_resolution_clock::now();
    duration = end - start;
}

void runTests( const vector<string>& filenames ){
    int threadsNumber = filenames.size();
    OptimizedStructure structure(2);
    vector<vector<Operation>> operations(threadsNumber);
    for ( int i = 0; i < threadsNumber; ++i ){
        operations[i] = readFile( filenames[i] );
    }
    vector<chrono::duration<double, milli>> threadTimes(threadsNumber);
    auto startTotal = chrono::high_resolution_clock::now();
    vector <jthread> threads;
    for ( int i = 0; i < threadsNumber; ++i ){
        threads.emplace_back([&structure, &operations, &threadTimes, i](){
            worker(structure, operations[i], threadTimes[i] );
        });
    }
    threads.clear();
    auto endTotal = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> duration_total = endTotal - startTotal;
    cout << "Загальний час: " << fixed << setprecision(2) 
              << setw(8) << right << duration_total.count() << " мс\n";
    if ( threadsNumber > 1){
        for ( int i = 0; i < threadsNumber; ++i ){
            cout << "    |-- Час потоку " << i << " (" << filenames[i] << "): "
                      << setw(8) << right << threadTimes[i].count() << " мс\n";
        }
    }
}

int main(){
    system("chcp 65001");
    vector <Operation> ops = {
        {Operation::READ, 0},
        {Operation::WRITE, 0, 1},
        {Operation::READ, 1},
        {Operation::WRITE, 1, 1},
        {Operation::STRING}
    };
    vector <double> probabilities1 = {0.10, 0.10, 0.50, 0.10, 0.20};
    vector <double> probabilities2 = {0.20, 0.20, 0.20, 0.20, 0.20};
    vector <double> probabilities3 = {0.05, 0.05, 0.05, 0.05, 0.80};
    FileGenerator generator1( ops, probabilities1 );
    FileGenerator generator2( ops, probabilities2) ;
    FileGenerator generator3( ops, probabilities3 );
    generator1.generate( "Case1_1.txt", 1000000 );
    generator1.generate( "Case1_2.txt", 1000000 );
    generator1.generate( "Case1_3.txt", 1000000 );
    generator2.generate( "Case2_1.txt", 1000000 );
    generator2.generate( "Case2_2.txt", 1000000 );
    generator2.generate( "Case2_3.txt", 1000000 );
    generator3.generate( "Case3_1.txt", 1000000 );
    generator3.generate( "Case3_2.txt", 1000000 );
    generator3.generate( "Case3_3.txt", 1000000 );

    cout << "Імовірності задані в умові" << endl;
    runTests( {"Case1_1.txt"});
    runTests( {"Case1_1.txt", "Case1_2.txt"});
    runTests( {"Case1_1.txt", "Case1_2.txt", "Case1_3.txt"});
    cout << endl;

    cout << "Імовірності рівні" << endl;
    runTests( {"Case2_1.txt"});
    runTests( {"Case2_1.txt", "Case2_2.txt"});
    runTests( {"Case2_1.txt", "Case2_2.txt", "Case2_3.txt"});
    cout << endl;

    cout << "Дуже велика ймовірність string" << endl;
    runTests( {"Case3_1.txt"});
    runTests( {"Case3_1.txt", "Case3_2.txt"});
    runTests( {"Case3_1.txt", "Case3_2.txt", "Case3_3.txt"});
    cout << endl;

    return 0;
}