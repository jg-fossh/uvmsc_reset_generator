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
File name    : reset_generator_driver.h
Author       : Jose R Garcia (jg-fossh@protonmail.com)
Project Name : UVMSC Reset Generator
Module Name  : reset_generator_driver
Description  : 

Additional Comments:
  
*/
#ifndef RESET_GENERATOR_DRIVER_H_
#define RESET_GENERATOR_DRIVER_H_

#include <systemc>
#include <uvm>

#include "reset_generator_if.h"
#include "reset_generator_seq_item.h"

//
class reset_generator_driver : public uvm::uvm_driver<reset_generator_seq> {
public:
    UVM_COMPONENT_UTILS(reset_generator_driver);

    sc_core::sc_event trig;
    
    // 
    reset_generator_config* cfg;

    reset_generator_driver(const uvm::uvm_component_name& name) : uvm::uvm_driver<reset_generator_seq>(name)
    {
        // Constructor implementation, if needed
    }

    virtual void build_phase(uvm::uvm_phase& phase){
        uvm::uvm_driver<reset_generator_seq>::build_phase(phase);
    // TBD
    }

    //virtual void reset_phase(uvm::uvm_phase& phase){
    //   if(cfg->has_pwr_on_rst) { hold_and_release(reset_type_enum::PWR_ON_RST); };
    //}

    virtual void run_phase(uvm::uvm_phase& phase){
        while (1) {
            reset_generator_seq tr;
    
            this->seq_item_port->get_next_item(tr);
            
            if (cfg->is_negated) {
                switch (tr.rst_state) {
                    case reset_state_enum::ASSERT_RST   : this->drive_low();  break;
                    case reset_state_enum::DEASSERT_RST : this->drive_high(); break;
                    case reset_state_enum::TRI_RST      : this->drive_tri();  break;
                }
            }
            else {
                switch (tr.rst_state) {
                    case reset_state_enum::ASSERT_RST   : this->drive_high(); break;
                    case reset_state_enum::DEASSERT_RST : this->drive_low();  break;
                    case reset_state_enum::TRI_RST      : this->drive_tri();  break;
                }
            }

            hold_and_release(tr.rst_type);

            if (cfg->is_negated) {
                switch (tr.rst_state) {
                    case reset_state_enum::ASSERT_RST   : this->drive_high(); break;
                    case reset_state_enum::DEASSERT_RST : this->drive_low();  break;
                    case reset_state_enum::TRI_RST      : this->drive_tri();  break;
                }
            }
            else {
                switch (tr.rst_state) {
                    case reset_state_enum::ASSERT_RST   : this->drive_low();  break;
                    case reset_state_enum::DEASSERT_RST : this->drive_high(); break;
                    case reset_state_enum::TRI_RST      : this->drive_tri();  break;
                }
            }
            // 
            this->seq_item_port->item_done(tr);
            this->trig.notify();
        }
    }

    private:
        //
        void drive_high(){
            this->cfg->vif->rst_o.write(true);
        }

        //
        void drive_low(){
            this->cfg->vif->rst_o.write(false);
        }

        //
        void drive_tri(){}

        //
        void hold_and_release(reset_type_enum reset){
            switch (reset) {
                case reset_type_enum::PWR_ON_RST      : 
                    sc_core::wait((cfg->PWR_ON_RST)*1.0, sc_core::SC_NS);
                    break;
                case reset_type_enum::SHORT_PULSE_RST : 
                    sc_core::wait((cfg->SHORT_PULSE_RST)*1.0, sc_core::SC_NS);
                    break;
                case reset_type_enum::LONG_PULSE_RST  : 
                    sc_core::wait((cfg->LONG_PULSE_RST)*1.0, sc_core::SC_NS);
                    break;
                case reset_type_enum::HOLD_RST         : 
                    break;
            }
        }
};

#endif // RESET_GENERATOR_DRIVER_H_

