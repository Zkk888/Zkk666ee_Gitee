import java.util.Collection;
import java.util.Map;

/**
 * @author King
 * Created: 2021-09-05 20:06
 */
public class Ognl {
	public static boolean isEmpty(Object o) throws IllegalArgumentException{
		if(o == null){
			return true;
		}

		if(o instanceof String){
			if(((String)o).trim().length() == 0){
				return true;
			}
		}else if(o instanceof Collection){
			if(((Collection)o).isEmpty()){
				return true;
			}
		}else if(o.getClass().isArray()){
			if(((Object[])o).length == 0){
				return true;
			}
		}else if(o instanceof Map){
			if(((Map)o).isEmpty()){
				return true;
			}
		}

		return false;
	}

	public static boolean isNotEmpty(Object o){
		return !isEmpty(o);
	}

	public static boolean isNull(Object o){
		return o == null;
	}

	public static boolean isNotNull(Object o){
		return o != null;
	}
}