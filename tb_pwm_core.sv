`timescale 1ns / 1ps

module tb_pwm_core;

    logic        clk = 0;
    logic        rst_n;
    logic        enable;
    logic [31:0] period;
    logic [31:0] duty;
    logic        pwm_out;
    logic        period_done;

    pwm_core dut (.*);

    always #5 clk = ~clk;            

    task automatic check(input int p, d, exp_high, exp_done);
        int high = 0;
        int done = 0;
        int n = (p == 0) ? 10 : p;

        @(negedge clk);
        enable = 0;                  
        @(negedge clk);
        period = p;
        duty   = d;
        enable = 1;

        repeat (n) begin
            @(negedge clk);
            if (pwm_out)     high++;
            if (period_done) done++;
        end

        assert (high == exp_high && done == exp_done)
            $display("PASS period=%0d duty=%0d", p, d);
        else
            $error("FAIL period=%0d duty=%0d high=%0d done=%0d", p, d, high, done);
    endtask

    initial begin
        rst_n  = 0;
        enable = 0;
        period = 0;
        duty   = 0;
        repeat (3) @(negedge clk);
        rst_n = 1;

        check(10, 3,  3,  1);          // normal
        check(10, 0,  0,  1);          // always low
        check(10, 15, 10, 1);          //  always high
        check(0,  3,  0,  0);          // stays off

        @(negedge clk);                // stays off
        period = 10;
        duty   = 3; 
        enable = 0;
        repeat (3) @(negedge clk);
        assert (!pwm_out && !period_done)
            $display("PASS disabled");
        else
            $error("FAIL disabled");

        $finish;
    end

endmodule