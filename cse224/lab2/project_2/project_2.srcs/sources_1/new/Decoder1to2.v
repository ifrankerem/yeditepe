`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 11/05/2026 02:10:39 AM
// Design Name: 
// Module Name: Decoder1to2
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


module Decoder1to2(

    input   wire E,
    input   wire A0,
    output  wire D0,
    output  wire D1

    );
    
    assign D0 = E & ~A0;
    assign D1 = E & A0;
    
endmodule
