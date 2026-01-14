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

struct STMT* Original_current_execute;
struct STMT* Original_next_execute;  

struct STMT* true_path_save;
struct STMT* false_path_save;
struct STMT* nextStatement_save;

bool LastStatement;

bool If_and_while_last_statement;

bool Checking_for_otherlaststatement;

bool lineNotFound;

int breakHitCounter;

bool GoodtoGo;

bool errorOccur;

bool printLineNum;

bool ToSkipped;

bool FollowPath;

void unlinking(struct STMT*& current, struct STMT*& next);

void linking(struct STMT*& current, struct STMT*& next);

void advancing(struct STMT*& current, struct STMT*& next);

void BreakLineHelper(int line,struct STMT* p,struct STMT* stopper);

void StepHelper(struct STMT*& current_execute, struct STMT*& next_execute);

void HelperBreakMatch(struct STMT* current_execute);

// void StepHelper();

void PrintLineHelper(bool printLineNum);

public:
  Debugger(struct STMT* program);

  ~Debugger();

  void run();
};
