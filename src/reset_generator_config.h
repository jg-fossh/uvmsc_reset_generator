/*
 
 Copyright (c) 2025, Jose R. Garcia (jg-fossh@protonmail.com)
 All rights reserved.

 
    Licensed under the Apache License, Version 2.0 (the
    "License"); you may not use this file except in
    compliance with the License.  You may obtain a copy of
    the License at
 
        http://www.apache.org/licenses/LICENSE-2.0
 
    Unless required by applicable law or agreed to in
    writing, software distributed under the License is
    distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
    CONDITIONS OF ANY KIND, either express or implied.  See
    the License for the specific language governing
    permissions and limitations under the License.

--------------------------------------------------------------------------------
File name    : reset_generator_config.h
Author       : Jose R Garcia (jg-fossh@protonmail.com)
Project Name : UVMSC Reset Generator
Module Name  : reset_generator_config
Description  :

Additional Comments:

*/
#ifndef RESET_GENERATOR_CONFIG_H_
#define RESET_GENERATOR_CONFIG_H_

#include <systemc>
#include <uvm>

#include "reset_generator_if.h"

//
class reset_generator_config : public uvm::uvm_object {
public:

   UVM_OBJECT_UTILS(reset_generator_config);
   // Constants
   int  PWR_ON_RST      = 250;
   int  SHORT_PULSE_RST = 100;
   int  LONG_PULSE_RST  = 1000;
   // Attributes
   bool is_negated     = false;
   bool has_pwr_on_rst = true;

   // THIS agent's Virtual Interface
   reset_generator_if* vif;

   // Constructor
   reset_generator_config(const std::string& name = "reset_generator_config") {};

   // // Print function
   virtual void do_print(const uvm::uvm_printer& printer) const {
      //
      printer.print_field_int("PWR_ON_RST",         PWR_ON_RST,      32, uvm::UVM_NORADIX, ".", "SC_NS");
      printer.print_field_int("SHORT_PULSE_RST",    SHORT_PULSE_RST, 32, uvm::UVM_NORADIX, ".", "SC_NS");
      printer.print_field_int("LONG_PULSE_RST",     LONG_PULSE_RST,  32, uvm::UVM_NORADIX, ".", "SC_NS");
      // //
      printer.print_string("is_negated",     (is_negated     ? "true" : "false"));
      printer.print_string("has_pwr_on_rst", (has_pwr_on_rst ? "true" : "false"));
   }
};

#endif /* RESET_GENERATOR_CONFIG_H_ */
