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
#include <algorithm>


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

  // Set up other variable
  this->State = "Loaded"; //Kepp track of state
  this-> errorOccur = false; // Keep track of error
  this->LastStatement = false; // Keep track whether we are in last statement
  this->breakHitCounter = 0; // Keep track whether a breakpoint has been hit or not

  this->Checking_for_otherlaststatement = false;
  this->If_and_while_last_statement = false;
  this->FollowPath = false;

  Original_current_execute = this->Program;;
  Original_next_execute;  
}


//
// destructor:
//
Debugger::~Debugger()
{
  ram_destroy(this->Memory);
}


//
// run:
//
// Run the debugger for one execution run of the input program.
//
void Debugger::run()
{
    string cmd;
    bool GoAhead = false;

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

    //
    // run program from current point until ither hit breakpoint, error occur, or program ends:
    //

    else if (cmd == "r") {
      // Reset GoodtoGo
      this->GoodtoGo = true;

      // While it is not completes, no error, and didn't hit a break point for first time, loop steps
      while (this->State != "Completed" && this->errorOccur == false && this->GoodtoGo == true) {
        StepHelper(Original_current_execute, Original_next_execute);
      }

      // Since it would never go to the portion of the "program has completed" during the this->State == "Completed") inside the helper function.
      if (GoAhead == true) {
        cout << "program has completed" << endl;
      }

      // already completed, go ahead say so next time
      else if (this->State == "Completed") {
        GoAhead = true;}


    } // else  if (cmd == "r")

    //
    // outputting the line # the debugger is going to execute next in the format “line n”. 
    //
    else if (cmd == "w") {
      PrintLineHelper(true);
    // }
  }

    //
    // prints information about the variable varname
    // if it exists in memory, otherwise outputs "no such variable"
    //
    else if (cmd == "p") {
      // cout << " "; // Provide space between command and variable input

      string varname;
      cin >> varname;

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
          
        else if (value->value_type  == RAM_TYPE_STR) {
          cout << name << " (str): " << value->types.s;}       

        else if (value->value_type  == RAM_TYPE_NONE) {
          cout << name << " (none): None";}    

        // Free existing variable from memory
        ram_free_value(value);
      }

    }

    //
    // print the entire program graph. Call the programgraph_print( ) function defined in “programgraph.h”
    // 
    else if (cmd == "pg") {
      programgraph_print(this->Program);
    }

    //
    // show (output) the contents of memory by calling ram_print( ) as defined in “ram.h”
    //
    else if (cmd == "sm") {
      ram_print(this->Memory);}

    //
    // show (output) the current state of the debugger. Output either “Loaded”, “Running”, or “Completed”
    //
    else if (cmd == "ss")
      cout << this->State << endl;


    //
    // set a breakpoint at line n. If line n does not exist in the program graph, output “no such line”. If a breakpoint already exists on line n, output
    // “breakpoint already exists”. Otherwise record the breakpoint in a data structure of your choice and output “breakpoint set”.
    // Once a breakpoint is set, the only way to remove a breakpoint is via “cb” or “rb”
    //
    else if (cmd == "b") {
      this->lineNotFound = true;
      int line;
      cin >> line;
      struct STMT* copy_program = this->Program;
      for (int numLine : this->VectorBreakpoint) {
        if (numLine == line) {
          lineNotFound = false;
          cout << "breakpoint already exists" << endl;
        }}

      if (this->lineNotFound == true) {
        // look through program and search for break line
        BreakLineHelper(line,copy_program, NULL);}

      if (this->lineNotFound == true) {
        cout << "no such line" << endl;
      }  
    
  }

  //
  // remove the breakpoint at line n. Output "breakpoint remove" of successfull. Else. "no such breakpoint"
  //
    else if (cmd == "rb") {
    int lineRemove;
    cin >> lineRemove;
    bool lineFound = false;

      // Loop through existing breakpoint
      for (size_t index = 0; index < this->VectorBreakpoint.size(); index++) {
        if (this->VectorBreakpoint[index] == lineRemove) {
          this->VectorBreakpoint.erase (this->VectorBreakpoint.begin() + index); // Convert index into iterator. Erase.
          lineFound = true; // line found
          cout << "breakpoint removed";
          break;
        }; // if
      } // for

      // If no line is found, then print "no such line"
      if (lineFound == false) {
        cout << "no such breakpoint";
      }
    }

  //  
  // List all breakpoint in ascending order. If no breakpoint, print "no breakpoints"
  //
    else if (cmd == "lb" ) {
      // If there is breakpointP(s), print in line in ascending order
      if (this->VectorBreakpoint.size() != 0) {
        sort(this->VectorBreakpoint.begin(), this->VectorBreakpoint.end());
        cout << "breakpoints on lines: "; 
        for (int numline : this->VectorBreakpoint){
          cout << numline << " ";}
        }
      // else, no breakpoint  
      else { 
        cout << "no breakpoints" << endl;
      }
    }
  
    //
    // clear all breakpoints. Output "breakpoints cleared", even without no breakpoint"
    //
    else if (cmd == "cb") {
        this->VectorBreakpoint.clear();
        cout << "breakpoints cleared" << endl;
      }
      else if (cmd == "s") {
        StepHelper(Original_current_execute, Original_next_execute);
      } // else if cmd == s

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
  // Check if the next will be the last statement; if yes, then set LastStatement to be true and State to be Completed

    if (current->stmt_type == STMT_ASSIGNMENT) {
      struct STMT_ASSIGNMENT* assignment = current->types.assignment;
      if (assignment->next_stmt != nullptr) {
        next = assignment->next_stmt;
        assignment->next_stmt = nullptr;
      }
      else {
        if (this->Checking_for_otherlaststatement == true) {
          cout << "Reached end of if-else-then" << endl;
          this->If_and_while_last_statement = true;
          this->Checking_for_otherlaststatement = false;
          }
        else {
          this->LastStatement = true;}
      }
    }
    else if (current->stmt_type == STMT_FUNCTION_CALL) {
      struct STMT_FUNCTION_CALL* function_call = current->types.function_call;
      if  (function_call->next_stmt != nullptr) {
        next = function_call->next_stmt;
        function_call->next_stmt = nullptr;}
      else {
        if (this->Checking_for_otherlaststatement == true) {
          cout << "Reached end of if-else-then" << endl;
          this->If_and_while_last_statement = true;
          this->Checking_for_otherlaststatement = false;
        }
        else {
        this->LastStatement = true;} }
    }

    else if (current->stmt_type == STMT_PASS) {
      struct STMT_PASS* pass = current->types.pass;
      if  (pass->next_stmt != nullptr) {
        next = pass->next_stmt;
        pass->next_stmt = nullptr;}
      else {
        if (this->Checking_for_otherlaststatement == true) {
          cout << "Reached end of if-else-then" << endl;
          this->If_and_while_last_statement = true;
          this->Checking_for_otherlaststatement = false;
        }
        else {
        this->LastStatement = true;}
      }
    }

    else if (current->stmt_type == STMT_IF_THEN_ELSE) {
      struct STMT_IF_THEN_ELSE* if_then_else = current->types.if_then_else;
      if  (if_then_else->next_stmt != nullptr) {
        next = if_then_else->next_stmt;
        if_then_else->next_stmt = nullptr;}
      else {
        if (this->Checking_for_otherlaststatement == true) {
         cout << "Reached end of if-else-then" << endl;
          this->If_and_while_last_statement = true;
          this->Checking_for_otherlaststatement = false;}
        else {
          this->LastStatement = true;};
      }
    }  
  } // unlinking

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
  else if (current->stmt_type == STMT_IF_THEN_ELSE) {
    struct STMT_IF_THEN_ELSE* if_then_else = current->types.if_then_else;
    if_then_else->next_stmt = next;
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

  else if (current->stmt_type == STMT_IF_THEN_ELSE) {
    struct STMT_IF_THEN_ELSE* if_then_else = current->types.if_then_else;
    current = if_then_else->next_stmt;
  }
}

void Debugger::BreakLineHelper(int line,struct STMT* p,struct STMT* stopper) {
  while (p != stopper) {

    if (p->stmt_type == STMT_ASSIGNMENT) {
      // cout << "assignment stmt" << endl; 
      struct STMT_ASSIGNMENT* assignment = p->types.assignment;
      if (p->line == line) {
        this->lineNotFound = false;
        this->VectorBreakpoint.push_back(line);
        cout << "breakpoint set" << endl;
        break;
      }
      p = assignment->next_stmt;
    }
    else if (p->stmt_type == STMT_FUNCTION_CALL){
      // cout << "function call stmt" << endl; 
      struct STMT_FUNCTION_CALL* function_call = p->types.function_call;
      if (p->line == line) {
        this->lineNotFound = false;
        this->VectorBreakpoint.push_back(line);
        cout << "breakpoint set" << endl;
        break;
      }
       p = function_call->next_stmt;
    }
    else if (p->stmt_type == STMT_IF_THEN_ELSE) {
      // Check the if_else_then statement itself.
      if (p->line == line) {
        this->lineNotFound = false;
        this->VectorBreakpoint.push_back(line);
        cout << "breakpoint set" << endl;
      }
      // cout << "if stmt" << endl; // print if statement
      struct STMT_IF_THEN_ELSE* if_then_else = p->types.if_then_else; // Access the STMT_IF_THEN_ELSE struct
      struct STMT* true_path = if_then_else->true_path; // Go inside the if statement body and recurse print
      if (true_path->line == line) {
        this->lineNotFound = false;
        this->VectorBreakpoint.push_back(line);
        cout << "breakpoint set" << endl;
        break;
      }
      BreakLineHelper(line,true_path,if_then_else->next_stmt); 

      struct STMT* false_path = if_then_else->false_path; //  print 

      if (false_path != NULL && false_path != if_then_else->next_stmt && if_then_else->next_stmt->line != if_then_else->false_path->line) {
        // cout << "else" << endl; // print if statement
        if (false_path->line == line) {
          this->lineNotFound = false;
          this->VectorBreakpoint.push_back(line);
          cout << "breakpoint set" << endl;
          break;
        }
        BreakLineHelper(line,false_path,if_then_else->next_stmt);
      }// if

      p = if_then_else->next_stmt;
    }// else if

    else if (p->stmt_type == STMT_WHILE_LOOP) {
      // cout << "while stmt" << endl; 
      struct STMT_WHILE_LOOP* while_loop = p->types.while_loop;
      struct STMT* loop_body = while_loop->loop_body;
      
      if (loop_body->line == line) {
        this->lineNotFound = false;
        this->VectorBreakpoint.push_back(line);
        cout << "breakpoint set" << endl;
        break;
      }
      BreakLineHelper(line,loop_body,p);
      p = while_loop->next_stmt;
    }

    else if (p->stmt_type == STMT_PASS) {
      // cout<< "pass stmt" << endl; 
      struct STMT_PASS* pass = p->types.pass;
      if (p->line == line) {
        this->lineNotFound = false;
        this->VectorBreakpoint.push_back(line);
        cout << "breakpoint set" << endl;
        break;
      }
      p = pass->next_stmt;
    }
  }
}

void Debugger::StepHelper(struct STMT*& current_execute, struct STMT*& next_execute) {
  this->ToSkipped = false;
  // Check state
  this->GoodtoGo = true;
  if (this->State == "Completed") {
    cout << "program has completed" << endl;
  }

  if (this->State == "Loaded") {
    this->State = "Running"; // Change to Running
  }

  if (this->State == "Running") {
    // cout << this->LastStatement << endl;
    // cout << this->State << endl;

    // check for breakpoiny
    for (int line : this->VectorBreakpoint) {
      if (line == current_execute->line) { // if a line match was found, check it had NOT been hit before
        if (this->breakHitCounter != 1 ) {
          if (current_execute->stmt_type == STMT_IF_THEN_ELSE) {
            struct STMT* current_copy = current_execute;
            struct STMT* next = current_execute;
            
            // Save and turn the branches to nullptr to avoid printing them 
            struct STMT* true_path_save = current_copy->types.if_then_else->true_path;
            current_copy->types.if_then_else->true_path = nullptr;

            struct STMT* false_path_save = current_copy->types.if_then_else->false_path;
            current_copy->types.if_then_else->false_path = nullptr;

            struct STMT* nextStatement_save = current_copy->types.if_then_else->next_stmt;
            current_copy->types.if_then_else->next_stmt = nullptr;

          // Once printed, connect it back together
          current_copy->types.if_then_else->true_path = true_path_save;
          current_copy->types.if_then_else->false_path = false_path_save;
          current_copy->types.if_then_else->next_stmt = nextStatement_save;}

        cout << "hit breakpoint at line " << current_execute->line << endl; // Print
        PrintLineHelper(false);
        this->breakHitCounter++;  // Increase counter
        this->GoodtoGo = false; // Set GoodtoGo to be false
        break;
      }
        else {
          this->GoodtoGo = true; // if it had been already hit before, then good to go
          break;}
      }
    } 
    // } // if had not hit a breakpoint

    if (this->GoodtoGo == true ) {
    // reset break hit counter for 
      this->breakHitCounter = 0 ;
      GoodtoGo = true;

    // Get the next statement and unlink
    unlinking(current_execute,next_execute);

    // // If STMT_IF_THEN_ELSE, execute expression
    if (current_execute->stmt_type == STMT_IF_THEN_ELSE) {
    struct RAM_VALUE* condition_expression = execute_expr(current_execute,this->Memory, current_execute->types.if_then_else->condition);

      //if expression failed
      if (condition_expression == nullptr) {
        ram_free_value(condition_expression);
        this->State = "Completed";
        this->errorOccur = true;

        //If not the last statement, link again
        if (this->LastStatement == false) {
        linking(current_execute, next_execute);}
      } 
      
      // if expression succeed
      else {
        // if condition was not met, then go to false path
        if (condition_expression->types.i == 0) {
          linking(current_execute, next_execute); // Link it back again to avoid losing the next statement
          ram_free_value(condition_expression); // free copy of ram
          //
          if (current_execute->types.if_then_else->next_stmt->line != current_execute->types.if_then_else->false_path->line){
            this->ToSkipped = true;
            current_execute = current_execute->types.if_then_else->false_path; 
          }
          //
          else {
          current_execute = current_execute->types.if_then_else->false_path; // Make false path the current
          unlinking(current_execute, next_execute); // Unlink again, now next_execute is the next statement from within the if_else_then
          }    
        }
        //else, go to true path
        else  {
          linking(current_execute, next_execute); // Link it back again to avoid losing the next statement from within the if_else_then  
          ram_free_value(condition_expression); // free copy of ram
          // current_execute = current_execute->types.if_then_else->true_path; // Make true path the current
          unlinking(current_execute, next_execute); // Unlink again 
          this->FollowPath = true;
        }
    }  
  }
  bool Continue = true;
  if (this->ToSkipped == false) {
    if (current_execute->stmt_type != STMT_IF_THEN_ELSE) { 
    // Call  execute() to execute the current statement
    struct ExecuteResult results = execute(current_execute, this->Memory);
    // If error, put state as completed and link again, if applicable  
    if (results.Success == false) {
        this->State = "Completed";
        this-> errorOccur = true;
        Continue = false;

        //If not the last statement, link again
        if (this->LastStatement == false)  {
          linking(current_execute, next_execute);}
        }

      // If run successfully      
      else {
          // If the if-else last statement is at the last statement and general last statement is still not on the last statement
          // link  back to original and advance
          if (this->If_and_while_last_statement == true){
              if (this->LastStatement == false) {
              // relink the program
              linking(current_execute, next_execute);

              // Advance current to be next.
              advancing(current_execute,next_execute);

              // Reset
              this->If_and_while_last_statement = false;}
        }

        else if (this->LastStatement == false) {
            // relink the program
              linking(current_execute, next_execute);

            // Advance current to be next.
              advancing(current_execute,next_execute);}

          // else, if the last statement, change state to Completed. Program has ended
          else { 
              this->State = "Completed";}
       } // else if run successfully  
      }
      else {
          if (this->FollowPath == true ) {
          linking(current_execute, next_execute);
          current_execute = current_execute->types.if_then_else->true_path; 
          this->FollowPath = false;
       }
    }
    }
  }
   } // if running
  // cout << this->State << endl;
  }


void Debugger::PrintLineHelper(bool printLineNum) {
  // Create a copy of the current program to avoid influencing current program outside of of the w command (Else, using both w and s would result in a statement getting skipped)  
    struct STMT* current_copy = Original_current_execute;
    struct STMT* next_copy;

    if (this->State == "Loaded" ) {
    // Access the line number of the first statement
    int currentLine = this->Program->line;
    // print put line number
    if (printLineNum == true) {
    cout << "line " << currentLine << endl;}

    // Unlink and get current program
    unlinking(current_copy,next_copy);
    programgraph_print(current_copy); 

    // if not the last statement, relink
      if (this->LastStatement == false) {
    // relink the program
      linking(current_copy, next_copy);}
                
    //else, it is completed  
      else {
      this->State = "Completed";}
    } 
  if (this->State == "Running" ) {
      // Access the line number of the current statement
      int currentLine = current_copy->line;
      // print put line number
      if (printLineNum == true)  {
      cout << "line " << currentLine << endl;}

      // Unlink and get current program
      unlinking(current_copy,next_copy);

      if (current_copy->stmt_type == STMT_IF_THEN_ELSE) {
          // Save and turn the branches to nullptr to avoid printing them 
          struct STMT* true_path_save = current_copy->types.if_then_else->true_path;
          current_copy->types.if_then_else->true_path = nullptr;

          struct STMT* false_path_save = current_copy->types.if_then_else->false_path;
          current_copy->types.if_then_else->false_path = nullptr;

          struct STMT* nextStatement_save = current_copy->types.if_then_else->next_stmt;
          current_copy->types.if_then_else->next_stmt = nullptr;

          programgraph_print(current_copy); 

          // Once printed, connect it back together
          current_copy->types.if_then_else->true_path = true_path_save;
          current_copy->types.if_then_else->false_path = false_path_save;
          current_copy->types.if_then_else->next_stmt = nextStatement_save;
      }  

      else {
        programgraph_print(current_copy); } // Avoid double printing when current_copy->stmt_type == STMT_IF_THEN_ELSE

      // if not the last statement, relink
      if (this->LastStatement == false) {
        // relink the program
        linking(current_copy, next_copy);}
    }
  else if (this->State == "Completed"){
      cout << "completed execution" << endl;
  }
}