`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 11/05/2026 12:13:33 AM
// Design Name: 
// Module Name: twos_complement_tb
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


module twos_complement_tb;

reg [7:0]   test_in;
wire [7:0]   test_out;


twos_complement uut(

    .in(test_in),
    .out(test_out)
);

initial begin
    test_in = 8'd0;
    #10;
    if(test_out !== 8'h00)
        $fatal(1,"0 testi hatali");
        
    test_in = 8'd1;
    #10;
    if(test_out !== 8'hFF)
        $fatal(1,"1 testi hatali");
        
    test_in = 8'd5;
    #10;
    if(test_out !== 8'hFB)
        $fatal(1,"5 testi hatali");
        
        
    test_in = 8'd128;
    #10;
    if(test_out !== 8'h80)
        $fatal(1,"128 testi hatali");
        
    $display("Tum testler gecti.");
    $finish;
end
    
endmodule
