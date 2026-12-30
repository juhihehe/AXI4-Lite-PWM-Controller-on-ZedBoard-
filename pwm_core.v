`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 12/26/2026 08:43:30 PM
// Design Name: 
// Module Name: pwm_core
// Project Name: 
// Target Devices: 
// Tool Versions: 
// Description: 
// 
// Dependencies: 
// 
// Revision:
// Revision 0.01 - File Created
// Additional Comments:
// 
//////////////////////////////////////////////////////////////////////////////////

module pwm_core (
    input         clk,
    input         rst_n,
    input         enable,
    input  [31:0] period,
    input  [31:0] duty,
    output        pwm_out,
    output        period_done
);
reg [31:0]cnt;
wire [31:0]limit=period-1;
wire running=(period!=0&&rst_n&&enable);
always@(posedge clk)begin
if(!running||cnt>=limit) cnt<=32'd0;
else cnt<=cnt+1'b1;
end
assign pwm_out=(cnt<duty&&running);
assign period_done=(cnt==limit)&&running;
endmodule
