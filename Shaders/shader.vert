#version 330 core                                                           
    layout(location = 0) in vec3 pos;                                       
                                                                            
    out vec4 Vcol;                                                         
                                                                           
    uniform mat4 model;                                                   
                                                                         
    uniform mat4 projection;                                            
                                                                         
    void main()                                                         
{                                                                         
        gl_Position = projection * model * vec4( pos , 1.0);             
                                                                        
        // Set the vertex color based on the position clamped to [0, 1]  
        Vcol = vec4(clamp(pos, 0.0, 1.0), 1.0);                         
} 