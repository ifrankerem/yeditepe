`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 11/05/2026 02:45:42 AM
// Design Name: 
// Module Name: Decoder2to4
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


module Decoder2to4(

    input wire E,
    input wire A0,
    input wire A1,
    
    output wire D0,
    output wire D1,
    output wire D2,
    output wire D3

);

wire enable_low;
wire enable_high;

Decoder1to2 first(

    .E(E),
    .A0(A0),
    .D0(enable_low),
    .D1(enable_high)
);


Decoder1to2 low_pair(

    .E(enable_low),
    .A0(A1),
    .D0(D0),
    .D1(D1)
);


Decoder1to2 high_pair(

    .E(enable_high),
    .A0(A1),
    .D0(D2),
    .D1(D3)
);





endmodule
