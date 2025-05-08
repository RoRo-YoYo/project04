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
: Program(program)
{
  // Create RAM Memory
  this->Memory = ram_init();
  this->State = "Loaded";
  this->LastStatement = false;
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

 // Set up current and next statement
    struct STMT* current_execute = this->Program;
    struct STMT* next_execute;  
    cout << current_execute << endl;


  //
  // command loop until quit is entered:
  //
  while (true) {
    
    cout << endl;
    cout << "Enter a command, type h for help. Type r to run. > " << endl;
    // cin >> cmd;
    getline(cin,cmd);
    string subcmd = cmd.substr(0, 2);

    if (cmd == "q") {
      break;
    }

    //
    // outputting the line # the debugger is going to execute next in the
    // format “line n”. 
    //
    else if (cmd == "w") {
      // Access the line number of the current statement and print out statement

      if (this->LastStatement != true) {

      // Create a copy of the current program to avoid influencing it outside of of the w command (Else, using both w and s would result in statement getting skipped)  
      STMT* current_copy = current_execute;
      int currentLine = current_copy->line;
      cout << "line " << currentLine << endl;

      // Get the next statement and unlink
      unlinking(current_copy,next_execute);
      cout << "unlinking" << endl;
      cout << current_copy << endl;

      programgraph_print(current_copy);

      // relink the program
      linking(current_copy, next_execute);
                    cout << "relink" << endl;
          
      // advance current and next. Unlinked again
      advancing(current_copy,next_execute);
      cout << "advancing" << endl;
      }

    }

    //
    // prints information about the variable varname
    // if it exists in memory, otherwise outputs "no such variable"
    //
    else if (cmd == "p") {
      cout << "p is pressed";
      cout << " " ; // Provide space between command and variable input

      string varname;
      cin >> varname;

      cout << "input proceed" << endl;

      const char* name = varname.c_str();
      struct RAM_VALUE* value = ram_read_cell_by_name(this->Memory, (char*) name);

      if (value == NULL) {
        cout << "no such variable" << endl;
      }
      else {
        if (value->value_type  == RAM_TYPE_INT) {
          cout << name << " (int): " << value->types.i;}

        else if (value->value_type  == RAM_TYPE_PTR) {
          cout << name << " (ptr): " << value->types.i;}

        else if (value->value_type  == RAM_TYPE_BOOLEAN) {
          cout << name << " (bool): " << value->types.i;}    

        else if (value->value_type  == RAM_TYPE_REAL) {
          cout << name << " (real): " << value->types.d;}  
          
        else if (value->value_type  == RAM_TYPE_PTR) {
          cout << name << " (str): " << value->types.s;}       

        else if (value->value_type  == RAM_TYPE_NONE) {
          cout << name << " (none): None";}    

        // Free existing variable from memory
        ram_free_value(value);
      }

    }

    //
    // print the entire program graph. Call the programgraph_print( )
    // function defined in “programgraph.h”
    // 
    else if (cmd == "pg") {
      programgraph_print(this->Program);
    }
    //
    // show (output) the contents of memory by calling ram_print( )
    // as defined in “ram.h”
    //
    else if (cmd == "sm") {
      ram_print(this->Memory);
    }

    //
    // show (output) the current state of the debugger. Output either “Loaded”, “Running”, or “Completed”
    else if (cmd == "ss")
      cout << this->State << endl;

    //
    // set a breakpoint at line n. If line n does not exist
    // in the program graph, output “no such line”. If a breakpoint already exists on line n, output
    // “breakpoint already exists”. Otherwise record the breakpoint in a data structure of your choice and output “breakpoint set”.
    // Once a breakpoint is set, the only way to remove a breakpoint is via “cb” or “rb”
    //

    // Check for "b " and if it's exactly three characters
    else if (subcmd == "b " && cmd.length() == 3) {
      cout << "b n is pressed" << endl;
      cout << cmd[2] << endl;
      int nvalue = cmd[2] ;
      cout << nvalue << endl;

    }

    else if (cmd == "s") {
      cout << "S has been pressed" << endl;
      // Check state
      if (this->State == "Completed") {
        cout << "program has executed" << endl;
      }

      if (this->State == "Loaded") {
        this->State = "Running";
        cout << "Was loaded. Now running" << endl;
      }

      if (this->State == "Running") {
        cout << "Now running" << endl;

      // Get the next statement and unlink
        unlinking(current_execute,next_execute);
        cout << "unlinking" << endl;
        cout << current_execute << endl;

        // if is is not the last statement, continue
        if (this->LastStatement != true) {

      // Call  execute( ) to execute the current statement
         struct ExecuteResult results = execute(current_execute, this->Memory);
         //cout << results.LastStmt << endl;
         cout << "execution" << endl;

         // If execution sucess, continue
         if (results.Success == true) {
          cout << "Execute Success" << endl; 
          cout << results.LastStmt << endl;


           // relink the program
          linking(current_execute, next_execute);
          cout << "relink" << endl;

          // advance current and next. Unlinked again
          advancing(current_execute,next_execute);
          cout << "advancing" << endl;
          //  cout << current_execute << endl;
         }

         else { 
          // Don't continue with relinking/advancing. Change State to Completed
          cout << "Execute Failed" << endl; 
          this->State = "Completed";
         }


        }
      
      }// if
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

//
// Given current, save the next statement and make the current next pointer into nullptr
//
void Debugger::unlinking(struct STMT*& current, struct STMT*& next) {
  // Check if current has already reach last statement; if yes, then set LastStatement to be true and State to be Completed
  if (current == NULL) {
    cout << "Now NULL" << endl;
    this->LastStatement = true;
    this->State = "Completed";
  }

  else {
    // cout << current << endl;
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
      pass->next_stmt = nullptr;
    }
  } // else

}

//
// Given current with nullptr as next statement, link it again by making the current's next point to the previously saved next
//
void Debugger::linking(struct STMT*& current, struct STMT*& next) {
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

//
// Assign current to be the next. Call unlink to save the next pointer while unliking it at the same time
//
void Debugger::advancing(struct STMT*& current, struct STMT*& next) {
  if (current->stmt_type == STMT_ASSIGNMENT) {
    struct STMT_ASSIGNMENT* assignment = current->types.assignment;
    current =  assignment->next_stmt;
  }

  else if (current->stmt_type == STMT_FUNCTION_CALL) {
    struct STMT_FUNCTION_CALL* function_call = current->types.function_call;
    current = function_call->next_stmt;
  }

  else if (current->stmt_type == STMT_PASS) {
    struct STMT_PASS* pass = current->types.pass;
    current = pass->next_stmt;
  }
}
