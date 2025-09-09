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
File name    : reset_generator_seq_lib.h
Author       : Jose R Garcia (jg-fossh@protonmail.com)
Project Name : UVMSC Reset Generator
Module Name  : reset_generator_seq
Description  : 

Additional Comments:
  
*/
#ifndef RESET_GENERATOR_SEQ_LIB_H
#define RESET_GENERATOR_SEQ_LIB_H

#include <systemc>
#include <uvm>

#include "reset_generator_seq_item.h"

//
class reset_generator_base_seq : public uvm::uvm_sequence<reset_generator_seq> {
public:

   // UVM object utilities macro
   UVM_OBJECT_UTILS(reset_generator_base_seq);

   reset_generator_seq* req{nullptr};
   reset_generator_seq* rsp{nullptr};

    // Constructor
    reset_generator_base_seq(const std::string& name = "reset_generator_base_seq") : uvm::uvm_sequence<reset_generator_seq>(name) {
        // 
      req = reset_generator_seq::type_id::create();
      rsp = reset_generator_seq::type_id::create();
    }

  ~reset_generator_base_seq(){
	  delete(req);
	  delete(rsp);
  }

  // 
  virtual void body()
  {
    start_item(req);
    // TBD
    finish_item(req);
    get_response(rsp);
    //
    std::ostringstream msg;
    //msg << get_sequence_path();
    msg << req->convert2string();
    UVM_INFO(get_name()+"::"+__func__, msg.str(), uvm::UVM_FULL);
  }

};

//
class reset_generator_pwrn_seq : public reset_generator_base_seq {
public:

   // UVM object utilities macro
   UVM_OBJECT_UTILS(reset_generator_pwrn_seq);

   reset_generator_seq* req{nullptr};
   reset_generator_seq* rsp{nullptr};

    // Constructor
    reset_generator_pwrn_seq(const std::string& name = "reset_generator_pwrn_seq") : reset_generator_base_seq(name) {
        // 
      req = reset_generator_seq::type_id::create();
      rsp = reset_generator_seq::type_id::create();
    }

  ~reset_generator_pwrn_seq(){
	delete(req);
	delete(rsp);
  }


  virtual void body()
  {
    req->rst_state = reset_state_enum::ASSERT_RST;
    req->rst_type  = reset_type_enum::PWR_ON_RST;

    start_item(req);
    // TBD
    finish_item(req);
    get_response(rsp);

    //
    std::ostringstream msg;
    msg << get_sequence_path();
    UVM_INFO(get_type_name(), msg.str(), uvm::UVM_HIGH);
  }

};

#endif // RESET_GENERATOR_SEQ_LIB_H
