// ROOT PAGE HTML
/*
% -> &#37;
*/
static const char WEB_ROOT_PAGE_ALL[] PROGMEM = R"rawliteral(<html lang='%{Language}%'><head><meta charset='utf-8'><meta name='viewport' content='width=device-width, initial-scale=1, shrink-to-fit=no'><title>Smogly - %{CurrentPageTitle}%</title>%{WEB_PAGE_CSS}%</head><body>
	<nav class='navbar navbar-expand-lg navbar-dark bg-dark' style='padding-left:15&#37;'>
	%{SMOGLY_LOGO_URL}%
	  <button class='navbar-toggler' type='button' data-toggle='collapse' data-target='#navbarColor02' aria-controls='navbarColor02' aria-expanded='false' aria-label='Toggle navigation'>
	  <span class='navbar-toggler-icon'></span>
	  </button>
	  <div class='collapse navbar-collapse' id='navbarColor02' style='padding-left:2rem'>
	    <ul class='navbar-nav mr-auto'>
	      <li class='nav-item'>
	        <a class='nav-link' href='/'>%{IndexPageTitle}%</a>
	      </li>
	      <li class='nav-item'>
	        <a class='nav-link' href='/config'>%{ConfigPageTitle}%</a>
	      </li>
		  <li class='nav-item'>
		  	<a class='nav-link' href='/update'>%{UpdatePageTitle}%</a>
		  </li>
	    </ul>
		</div></nav>
					<main role='main' class='container'><div class='jumbotron'>
						<center><h1>Smogly</h1><br>
						%{WEB_UPDATE_INFO_WARNING}%
						%{WEB_ROOT_PAGE_MEASUREMENTS_THP1}%
						%{WEB_ROOT_PAGE_MEASUREMENTS_AIR}%
						%{WEB_ROOT_PAGE_LUFTDATEN_GRAPH}%
			<br><hr><center><a href='https://smogly.org/' target='_blank' rel='noopener noreferrer'>Smogly</a> &#9830; <a href='https://hs-silesia.pl' target='_blank' rel='noopener noreferrer'>Hackerspace Silesia</a> &#9830;
											<script type='text/javascript'>
										  		document.write(new Date().getFullYear());
											</script>
											</center></div></main>
					<script src='https://code.jquery.com/jquery-3.4.1.slim.min.js' integrity='sha384-J6qa4849blE2+poT4WnyKhv5vZF5SrPo0iEjwBvKU7imGFAV0wwj1yYfoRSJoZ+n' crossorigin='anonymous'></script>
					<script src='https://cdn.jsdelivr.net/npm/popper.js@1.16.0/dist/umd/popper.min.js' integrity='sha384-Q6E9RHvbIyZFJoft+2mJbHaEWldlvI9IOYy5n3zV9zzTtmI3UksdQRVvoxMfooAo' crossorigin='anonymous'></script>
					<script src='https://stackpath.bootstrapcdn.com/bootstrap/4.4.1/js/bootstrap.min.js' integrity='sha384-wfSDF2E50Y2D1uUdj0O3uMBJnjuUD4Ih7YwaYd1iqfktj0Uod8GCExl3Og8ifwB6' crossorigin='anonymous'></script>
					</body></html>)rawliteral";

			
static const char WEB_ROOT_PAGE_MEASUREMENTS_THP1[] PROGMEM = R"rawliteral(<h2>{TEXT_WEATHER}:</h2>
					<h3>{TEXT_TEMPERATURE}: {Temperature} °C</h3>
					<h3>{TEXT_HUMIDITY}: {Humidity} &#37;</h3>
					<h3>{TEXT_PRESSURE}: {Pressure} hPa</h3>
					<h3>{TEXT_DEWPOINT}: {Dewpoint} °C</h3><p>)rawliteral";

static const char WEB_ROOT_PAGE_MEASUREMENTS_THP2[] PROGMEM = R"rawliteral(
							<br><br>
							<h3>{TEXT_TEMPERATURE}: {Temperature} °C</h3>
							<h3>{TEXT_HUMIDITY}: {Humidity} %</h3>
							<h3>{TEXT_PRESSURE}: {Pressure} hPa</h3>
							<h3>{TEXT_DEWPOINT}: {Dewpoint} °C</h3><p>
							)rawliteral";
					
static const char WEB_ROOT_PAGE_MEASUREMENTS_AIR[] PROGMEM = R"rawliteral(<h2>{TEXT_AIRPOLLUTION}:</h2>
					<h3>PM1: {averagePM1} µg/m³</h3>
					<h3>PM2.5: {colorAveragePM25} {averagePM25} µg/m³</h3>
					<h3>PM10: {colorAveragePM10} {averagePM10} µg/m³</h3>)rawliteral";

static const char WEB_ROOT_PAGE_LUFTDATEN_PM_GRAPH[] PROGMEM = R"rawliteral(<hr>
						<iframe src='https://maps.sensor.community/grafana/d-solo/000000004/single-sensor-view?orgId=1&panelId=2&var-node={NODE_LUFTDATEN_ID}' frameborder='0' height='300px' width='100&#37;'></iframe><br/>
						<iframe src='https://maps.sensor.community/grafana/d-solo/000000004/single-sensor-view?orgId=1&panelId=1&var-node={NODE_LUFTDATEN_ID}' frameborder='0' height='300px' width='100&#37;'></iframe>)rawliteral";

static const char WEB_ROOT_PAGE_LUFTDATEN_TEMP_GRAPH[] PROGMEM = R"rawliteral(<br/>
						<iframe src='https://maps.sensor.community/grafana/d-solo/000000004/single-sensor-view?orgId=1&panelId=4&var-node={NODE_LUFTDATEN_THP_ID}' frameborder='0' height='300px' width='100&#37;'></iframe>)rawliteral";

static const char WEB_ROOT_PAGE_LUFTDATEN_HUMI_GRAPH[] PROGMEM = R"rawliteral(<br/>
						<iframe src='https://maps.sensor.community/grafana/d-solo/000000004/single-sensor-view?orgId=1&panelId=6&var-node={NODE_LUFTDATEN_THP_ID}' frameborder='0' height='300px' width='100&#37;'></iframe>)rawliteral";

static const char WEB_ROOT_PAGE_LUFTDATEN_PRESS_GRAPH[] PROGMEM = R"rawliteral(<br/>
						<iframe src='https://maps.sensor.community/grafana/d-solo/000000004/single-sensor-view?orgId=1&panelId=8&var-node={NODE_LUFTDATEN_THP_ID}' frameborder='0' height='300px' width='100&#37;'></iframe>)rawliteral";
