/*debugger.h*/

//
// Debugger for nuPython, C++ edition! Provides a simple gdb-like
// interface, with support for multiple breakpoints and step-by-step
// execution of nuPython, including if stmts. Uses nuPython interpreter 
// as execution engine.
//
// Author:
//   << ROCELYN YOUNG>
// 
// Initial template:
//   Ata Guvendi
//   Prof. Hummel
// Northwestern University
// CS 211
//

#pragma once

#include <vector>

#include "programgraph.h"
#include "debugger.h"
#include "execute.h"
#include "programgraph.h"
#include "ram.h"

using namespace std;


class Debugger
{
private:

struct STMT* Program;

// struct STMT* current_execute;
// struct STMT* next_execute;  

struct RAM* Memory;

string State;

vector<int> VectorBreakpoint;

struct STMT* current_execute;
struct STMT* next_execute;  

bool LastStatement;

bool lineNotFound;

int breakHitCounter;

bool GoodtoGo;

bool errorOccur;

void unlinking(struct STMT*& current, struct STMT*& next);

void linking(struct STMT*& current, struct STMT*& next);

void advancing(struct STMT*& current, struct STMT*& next);

void BreakLineHelper(int line,struct STMT* p,struct STMT* stopper);

void StepHelper();

public:
  Debugger(struct STMT* program);

  ~Debugger();

  void run();
};

