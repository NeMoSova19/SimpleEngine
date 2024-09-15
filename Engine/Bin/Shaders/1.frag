uniform sampler2D texture;
uniform bool hasTexture;
uniform vec4 mask;
uniform bool useMask;

void main()
{
	if(useMask){
		if((gl_FragCoord.y < mask.y-mask.w) || 
		(gl_FragCoord.y > mask.y) || 
		(gl_FragCoord.x < mask.x) ||
		(gl_FragCoord.x > mask.x+mask.z))
		{
			discard;
		}
	}
	
	vec4 pixel;
		
	if(hasTexture)
	{
		pixel = texture2D(texture, gl_TexCoord[0].xy);
	}
	else
	{
		pixel = vec4(1,1,1,1);
	}
	
	gl_FragColor = gl_Color * pixel;
}