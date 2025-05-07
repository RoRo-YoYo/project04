/*debugger.cpp*/

//
// Debugger for nuPython, C++ edition! Provides a simple gdb-like
// interface, with support for multiple breakpoints and step-by-step
// execution of nuPython, including if stmts. Uses nuPython interpreter 
// as execution engine.
//
// Author:
//   <<Rocelyn Young>
// 
// Initial template:
//   Ata Guvendi
//   Prof. Hummel
// Northwestern University
// CS 211
//

#include <iostream>
#include <string>

#include "debugger.h"
#include "execute.h"
#include "programgraph.h"
#include "ram.h"

using namespace std;


//
// constructor:
//
Debugger::Debugger(struct STMT* program)
{
  // Set up current and next statement
    struct STMT* current_execute = program;
    struct STMT* next_execute;

  // Get the next statement and unlink
  unlinking(current_execute,next_execute);
  
  // Create RAM Memory
  struct RAM* memory = ram_init();

  // Call  execute( ) to execute the current statement
  struct ExecuteResult results = execute(current_execute, memory);

  // relink the program
  linking(current_execute, next_execute);

  // advance current and next




  // advance current and next




}


//
// destructor:
//
Debugger::~Debugger()
{
}


//
// run:
//
// Run the debugger for one execution run of the input program.
//
void Debugger::run()
{
  string cmd;
  
  //
  // command loop until quit is entered:
  //
  while (true) {
    
    cout << endl;
    cout << "Enter a command, type h for help. Type r to run. > " << endl;
    cin >> cmd;
    
    if (cmd == "q") {

      break;
    }
    else if (cmd == "h") {
      
      cout << "Available commands:"
        << endl << "r -> Run the program / continue from a breakpoint"
        << endl << "s -> Step to next stmt by executing current stmt"
        << endl << "b n -> Breakpoint at line n"
        << endl << "rb n -> Remove breakpoint at line n"
        << endl << "lb -> List all breakpoints"
        << endl << "cb -> Clear all breakpoints"
        << endl << "p varname -> Print variable"
        << endl << "pg -> Program graph"
        << endl << "sm -> Show memory contents"
        << endl << "ss -> Show state of debugger"
        << endl << "w -> What line are we on?"
        << endl << "q -> Quit the debugger"
        << endl;
    }
    else {
      
      cout << "unknown command" << endl;
    }
    
  }//while
  
}//run

void Debugger::unlinking(struct STMT* current, struct STMT* next) {
  if (current->stmt_type == STMT_ASSIGNMENT) {
    struct STMT_ASSIGNMENT* assignment = current->types.assignment;
    next = assignment->next_stmt;
    assignment->next_stmt = nullptr;
  }
  else if (current->stmt_type == STMT_FUNCTION_CALL) {
    struct STMT_FUNCTION_CALL* function_call = current->types.function_call;
    next = function_call->next_stmt;
    function_call->next_stmt = nullptr;
  }

  else if (current->stmt_type == STMT_PASS) {
    struct STMT_PASS* pass = current->types.pass;
    next = pass->next_stmt;
    current->types.pass = nullptr;
  }
}

void Debugger::linking(struct STMT* current, struct STMT* next) {
  if (current->stmt_type == STMT_ASSIGNMENT) {
    struct STMT_ASSIGNMENT* assignment = current->types.assignment;
    assignment->next_stmt = next;
  }

  else if (current->stmt_type == STMT_FUNCTION_CALL) {
    struct STMT_FUNCTION_CALL* function_call = current->types.function_call;
    function_call->next_stmt = next;
  }

  else if (current->stmt_type == STMT_PASS) {
    struct STMT_PASS* pass = current->types.pass;
    pass->next_stmt = next;
  }
}
