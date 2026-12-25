#include "graphics/animation.h"

bool animation_next(Animation* animation){
	bool loop = false;
	
	if(animation->current_frame == animation->length)
		if(animation->direction){
			animation->current_frame = animation->length;

			animation->current_rect.x =
				animation->current_rect.w * animation->length;
		}
		else{
			animation->current_frame = 0;
			
			animation->current_rect.x = 0;
		}

		loop = true;
	} else if(animation->direction){
		animation->current_frame--;

		animation->current_rect.x -= animation->current_rect.w;
	} else{
		animation->current_frame++;

		animation->current_rect.x += animation->current_rect.w;
	}

	return loop;
}
