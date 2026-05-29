#include <cstdint>
#include <cstddef>


class TinyPacket {
public: 
    volatile uint8_t* r;
    
    explicit TinyPacket(volatile uint8_t* r) : r(r) {
      
        }
        
        
    uint8_t read_base() {
        
        return r[1];
    }
    
    uint8_t read_counter() {
        
        return r[2];
    
    }

    void write_wait() {
        r[0] = 1;
        r[1] = 1;
    }
    
    void wait_write() {
        r[0] = 0;
        r[1] = 0;
    }
    
    void wait_read() {
        r[0] = 1;
        r[1] = 0;
    }
    
    void read_wait() {
        r[0] = 0;
        r[1] = 1;
        
    }
    
    
    uint8_t write_data(uint8_t* b, size_t size) {
        if (read_sig() == 0) {
            init();
            write_wait();
            
            for (size_t i = 0; i < size; ++i)
                r[3 + i] = b[i];
            wait_read();
            return 0;
        }

        else if ((read_sig() == 1) and (read_base() == 1) and (read_counter() == 1)) {
           
            for (size_t i = 0; i < size; ++i)
                r[3 + i] = b[i];
            wait_read();
            return 0;
        }

        return 1; //currently unable to writing/reading/waiting
    }
    
        
    void init() {
        r[0] = 1;
    }
    
    void deinit() {
        
        r[0] = 0;    
    }
    
    bool read_sig() {
        return r[0];
    }
    

    volatile uint8_t* read_data() {
        if (read_sig() == 0) {
            return nullptr; // currently unable to read due to signal (special handling)
        }

        else if ((read_sig() == 1) and (read_base() == 0) and (read_counter() == 1)) {
          
            return r + 3;
      
        }

        return nullptr; //currently unable to read due to writing/waiting        
        
    }
    

    uint8_t finish_reading() {
        
        if ((read_base() == 0) and (read_counter() == 1)) {
            
            wait_read();
            return 0;
        }
        
        return 4; //unable to finish reading
    }
    
    void ready_write() {
        write_wait();
    }

};
