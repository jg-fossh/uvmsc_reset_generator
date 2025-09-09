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
File name    : reset_generator_seq_item.h
Author       : Jose R Garcia (jg-fossh@protonmail.com)
Project Name : UVMSC Reset Generator
Module Name  : reset_generator_seq
Description  : 

Additional Comments:
  
*/
#ifndef RESET_GENERATOR_SEQ_H
#define RESET_GENERATOR_SEQ_H

#include <systemc>
#include <uvm>
#include <algorithm>


// Reset State Enum definition
typedef enum {
    ASSERT_RST,
    DEASSERT_RST,
    TRI_RST
} reset_state_enum;

// Reset Types Enum definition
typedef enum {
    PWR_ON_RST,
    SHORT_PULSE_RST,
    LONG_PULSE_RST,
    HOLD_RST
} reset_type_enum;

class reset_generator_seq : public uvm::uvm_sequence_item {
public:

    reset_state_enum rst_state;
    reset_type_enum  rst_type;

    // UVM object utilities macro
    UVM_OBJECT_UTILS(reset_generator_seq);

    // Constructor
    reset_generator_seq(const std::string& name = "reset_generator_seq") : uvm::uvm_sequence_item(name) {
        // 
        rst_state = ASSERT_RST;
        rst_type  = PWR_ON_RST;
    }

    // Print function
    virtual void do_print(const uvm::uvm_printer& printer) const {
        //
        printer.print_string("rst_state", rst_state == ASSERT_RST   ? "ASSERTED" :
                                          rst_state == DEASSERT_RST ? "DEASSERTED" : "TRI-STATE");
        //
        printer.print_string("rst_type", rst_type == PWR_ON_RST      ? "POWER ON" :
                                         rst_type == SHORT_PULSE_RST ? "SHORT PULSE" :
                                         rst_type == LONG_PULSE_RST  ? "LONG PULSE" :
                                                                       "HOLD");
    }

    // Pack function
    virtual void do_pack(uvm::uvm_packer& p) const {
        p << (int)rst_state << (int)rst_type;
    }

    // Unpack function
    virtual void do_unpack(uvm::uvm_packer& p) {
        int state_enum;
        int type_enum;
        //
        p >> state_enum;
        p >> type_enum;
        rst_state = (reset_state_enum)state_enum;
        rst_type = (reset_type_enum)type_enum;
    }

    // Copy function
    virtual void do_copy(const uvm::uvm_object& rhs) {
        const reset_generator_seq* drhs = dynamic_cast<const reset_generator_seq*>(&rhs);
        if (!drhs) {
            UVM_FATAL("DO_COPY", "Object not of type reset_generator_seq");
        }
        //
        rst_state = drhs->rst_state;
        rst_type  = drhs->rst_type;
    }

    // Compare function
    virtual bool do_compare(const uvm::uvm_object& rhs, const uvm::uvm_comparer* comparer = NULL) const {
        const reset_generator_seq* drhs = dynamic_cast<const reset_generator_seq*>(&rhs);
        if (!drhs) {
            UVM_FATAL("DO_COMPARE", "Object not of type reset_generator_seq");
        }

        return (rst_state == drhs->rst_state && rst_type == drhs->rst_type);
    }

    // Convert to string function
    std::string convert2string() const {
        std::ostringstream str;
        //
        str << "\nSequence Item:";
        str << "\n  rst_state: " << ( rst_state == ASSERT_RST   ? "ASSERTED"   :
                                      rst_state == DEASSERT_RST ? "DEASSERTED" : "TRI-STATE");
        str << "\n  rst_type: " << ( rst_type == PWR_ON_RST      ? "POWER ON"    :
                                     rst_type == SHORT_PULSE_RST ? "SHORT PULSE" : 
                                     rst_type == LONG_PULSE_RST  ? "LONG PULSE"  :
                                                                   "HOLD");

        return str.str();
    }
};

#endif // RESET_GENERATOR_SEQ_H
