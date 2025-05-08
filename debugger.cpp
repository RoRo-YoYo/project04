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
    cin >> cmd;
    
    if (cmd == "q") {

      break;
    }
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



    //   if (current_execute->stmt_type == STMT_ASSIGNMENT) {
    //     struct STMT_ASSIGNMENT* assignment = current_execute->types.assignment;
    //     cout << assignment->var_name << " = "; // Print out variable name
      

    //     if ( assignment->rhs->types.expr != NULL) {
    //       if ( assignment->rhs->types.expr->isBinaryExpr == true) {
    //         cout << assignment->rhs->types.expr->lhs->element->element_value;
    //         cout << assignment->rhs->types.expr->rhs->element->element_value;

    //         cout << assignment->rhs->types.expr->
    //         //
    //         // MISSING BINARY EXPRESSION OPERATOR
    //         //
    //       }
    //       else {
    //         cout << assignment->rhs->types.expr->lhs->element->element_value;
    //       }

    //     } // if assignment->rhs->types.expr != NULL

    //     // Else, we have a function call as an assignment
    //     //
    //     else {
    //       struct FUNCTION_CALL* function_call = assignment->rhs->types.function_call;
    //       cout << function_call->function_name;
    //       struct ELEMENT* val = function_call->parameter;

    //       // If not parameter was given, print an empty parameter. Else, print out the parameter used
    //       if (val == NULL) {
    //         cout << "()" << endl;}
    //     else {
    //       cout << "('" << val->element_value << "')" << endl;
    //     }
    //     }
    // } // IF current_execute->stmt_type == STMT_ASSIGNMENT


    //   //
    //   // If a function call, acesss function. Print it out and it's parameter
    //   //
    //   else if (current_execute->stmt_type == STMT_FUNCTION_CALL) {

    //     struct STMT_FUNCTION_CALL* function_call = current_execute->types.function_call;
    //     cout << function_call->function_name;
    //     struct ELEMENT* val = function_call->parameter;
    //     // If not parameter was given, print an empty parameter. Else, print out the parameter used
    //     if (val == NULL) {
    //       cout << "()" << endl;
    //     }
    //     else {
    //       cout << "('" << val->element_value << "')" << endl;
    //     }
    //   } // ELSE IF current_execute->stmt_type == STMT_FUNCTION_CALL

    //   else if (current_execute->stmt_type == STMT_PASS) {
    //     cout << "pass" << endl;
    // } 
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

    //
    // outputting the line # the debugger is going to execute next in the
    // format “line n”. 
    //
    else if (cmd == "w") {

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
    current =  assignment->next_stmt ;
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
