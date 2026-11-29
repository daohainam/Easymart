<?php 
  function em_header_elements($action) 
  {
	$content = "<header>";
	$content .= "<action>$action</action>";
	$content .= "<version>1</version>";
	$content .= "</header>";	
	
	return $content;
  }
  
  function em_parse_products($p)
  {
	$r = array();
	$pp = explode("|", $p);
	
	if (!count($pp))
		return false;

		foreach ($pp as $i => $value) {
		$index = strpos($value, "$");
		
		if ($index === false)
		{
			return false;
		}

		$product_id = substr($value, 0, $index);
		$count = substr($value, $index + 1);
		
		//var_dump ($product_id);
		
		if (is_numeric($product_id) && is_numeric($count))
		{
			if (isset($r[$product_id]))
				return false;
				
			$r[(int)$product_id] = (int)$count;
		}
	}
	
	return $r;
  }
?>