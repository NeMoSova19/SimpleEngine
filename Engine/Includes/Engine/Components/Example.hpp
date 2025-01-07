#pragma once
#include <Engine/System/Component.hpp>
#define COMPONENT_DLL
/*Auto added if not*/
//#include "Example_generated.hpp"
/**/

struct /*Auto added if not*/COMPONENT_DLL/**/ Button : /*Auto added if not*/public virtual Object,/**/ public Component
{

	/*Auto added if not*/
	EMPTYCLASSREGISTER(Button)
	/**/
};


// было
struct MyButton : public Component {
	int a;
};

// стало
struct COMPONENT_DLL MyButton2 : public virtual Object, public Component {
	int a;


	EMPTYCLASSREGISTER(MyButton2)
};