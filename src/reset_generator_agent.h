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
File name    : reset_generator_agent.h
Author       : Jose R Garcia (jg-fossh@protonmail.com)
Project Name : UVMSC Reset Generator
Module Name  : reset_generator_agent
Description  : 

Additional Comments:
   
*/
#ifndef RESET_GENERATOR_AGENT_H_
#define RESET_GENERATOR_AGENT_H_

#include <systemc>
#include <uvm>

#include "reset_generator_config.h"
#include "reset_generator_driver.h"
#include "reset_generator_sequencer.h"

//------------------------------------------------------------------
// Class: reset_generator_agent
//------------------------------------------------------------------
class reset_generator_agent : public uvm::uvm_agent {
public:
  //
  UVM_COMPONENT_UTILS(reset_generator_agent);

  //
  reset_generator_config*    cfg;
  reset_generator_driver*    drv;
  reset_generator_sequencer* sqr;

  // 
  reset_generator_agent(uvm::uvm_component_name name) : uvm::uvm_agent(name) {}

  // 
  ~reset_generator_agent(){
    if (sqr)
      delete sqr;

    if (drv) 
      delete drv;

    if (cfg) 
      delete cfg;
  }

  virtual void build_phase(uvm::uvm_phase& phase){
    uvm::uvm_agent::build_phase(phase);

    sqr = reset_generator_sequencer::type_id::create("sqr", this);
    assert(sqr);
    drv = reset_generator_driver::type_id::create("drv", this);
    assert(drv);
  }

  virtual void connect_phase(uvm::uvm_phase& phase){
    //
    drv->cfg = this->cfg;
    drv->seq_item_port.connect(sqr->seq_item_export);
  }

protected:
  int master_id;

};

#endif /* RESET_GENERATOR_AGENT_H_ */

