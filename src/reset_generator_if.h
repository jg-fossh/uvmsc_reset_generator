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
File name    : reset_generator_agent.cpp
Author       : Jose R Garcia (jg-fossh@protonmail.com)
Project Name : UVMSC Reset Generator
Module Name  : reset_generator_agent
Description  : 

Additional Comments:
  
*/
#ifndef RESET_GENERATOR_IF_H_
#define RESET_GENERATOR_IF_H_

#include <systemc>

// Define the reset_generator_if class
class reset_generator_if : public sc_core::sc_module {
public:
    
  SC_HAS_PROCESS(reset_generator_if);

  reset_generator_if(sc_core::sc_module_name name)
  : sc_module(name), 
  clk_i("clk_i"), 
  rst_o("rst_o"),
  has_checks(true),
  has_coverage(false)
  {
    SC_THREAD(proc);
    SC_THREAD(sync);
    sensitive << rst_o.default_event();                                                                                                                                                                     
    dont_initialize();
  }

  // Clock input signal
  sc_core::sc_in_clk clk_i;
  // Reset output signal
  sc_core::sc_signal<bool> rst_o;

  // Control flags
  bool has_checks;
  bool has_coverage;


  void proc(){}

  void sync(){ sc_core::wait(sc_core::SC_ZERO_TIME); }
};

#endif // RESET_GENERATOR_IF_H_

